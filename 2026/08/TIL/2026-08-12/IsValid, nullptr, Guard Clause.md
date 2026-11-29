# nullptr / IsValid / Guard Clause

## 공부하게 된 이유

UObject Pointer를 검사할 때 `!= nullptr`과 `IsValid()` 중 무엇을 써야 하는지, 그리고 어디까지 검사해야 하는지 헷갈렸다가 세 개념이 서로 다른 질문에 답한다는 것을 정리했다.

```text
nullptr      = 포인터 값이 대상을 가리키는가?
IsValid      = UObject가 지금 Gameplay 코드에서 사용 가능한 상태인가?
Guard Clause = 유효하지 않은 조건을 코드 흐름에서 어떻게 제거할 것인가?
```

## nullptr

```cpp
AActor* Target = nullptr;
if (Target != nullptr) { Target->DoSomething(); }
```

이 체크는 "Target Pointer Value가 null인가"만 확인한다. "이 UObject가 현재 Lifecycle상 사용 가능한가"까지 판단하지 않는다. Actor가 `Destroy()`를 호출해도 포인터 변수가 즉시 C++ `nullptr`로 바뀌는 것은 아니다 — UObject/Actor는 Unreal의 Object Lifecycle과 GC 규칙을 따른다. 그래서 `Pointer != nullptr`만으로 "지금 정상 Gameplay 객체로 사용할 수 있다"가 보장되지 않는다.

## IsValid

```cpp
if (IsValid(Target)) { Target->DoSomething(); }
```

`IsValid`는 Object가 non-null이면서 garbage 상태로 표시되지 않았을 때 통과한다. 즉 `IsValid()`는 "Unreal용 nullptr 대체제"가 아니라, non-null 여부와 UObject Lifecycle상 사용 가능한 상태를 함께 확인하는 것이다.

다만 모든 UObject 접근에 무조건 `IsValid`를 붙이는 것도 정답은 아니다. Constructor에서 반드시 생성되는 필수 Component라면 매 함수마다 `if (!IsValid(HealthComponent)) return;`만 반복하는 것이 오히려 구성 오류를 숨길 수 있다. 이런 경우 `ensureMsgf(HealthComponent, TEXT("..."))`처럼 개발 중 오류를 드러내는 방식이 더 적합할 수 있다. 검색 결과나 외부 Actor처럼 존재하지 않을 수 있는 값에는 `IsValid` 체크가 정상적인 방어 코드다. 판단은 "이 Reference가 Optional인가, Required인가"에서 시작한다.

### Strong/Weak Reference와의 관계

```cpp
UPROPERTY()
TObjectPtr<UObject> Object; // GC가 추적하는 Strong Reference
```

Strong Reference(GC가 이 UObject를 수집하지 않도록 유지하는 관계)와 `IsValid`(지금 사용 가능한가)는 다른 질문이다. Actor가 `Destroy()`되어 Gameplay에서 제거되는 상황에서도 "Strong Reference가 있으니 계속 유효하다"고 가정하면 안 된다.

```cpp
TWeakObjectPtr<AActor> WeakTarget; // 대상 Lifetime을 연장하지 않는 Non-owning Reference
if (AActor* Target = WeakTarget.Get()) { Target->DoSomething(); }
```

`TWeakObjectPtr`는 대상을 GC로부터 살려두지 않으므로, 사용하는 순간 `Get()`이나 `IsValid()`로 실제 대상이 살아있는지 매번 확인해야 한다.

| 형태 | 주요 질문 |
|---|---|
| `T*` Raw Pointer | 지금 null인가? Lifetime은 누가 보장하는가? |
| `UPROPERTY TObjectPtr<T>` | GC가 추적해야 하는 Persistent Strong Reference인가? |
| `TWeakObjectPtr<T>` | 대상이 사라질 수 있는 Non-owning Reference인가? |
| `IsValid(Object)` | 지금 UObject를 사용 가능한 상태로 볼 수 있는가? |

## Guard Clause

함수 초반에 실행할 수 없는 조건을 먼저 제거하는 Control Flow Pattern이다.

```cpp
// 중첩형
void AMyActor::Interact(AActor* Target)
{
    if (IsValid(Target))
    {
        if (Target != this)
        {
            if (Target->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
            {
                IInteractable::Execute_Interact(Target, this);
            }
        }
    }
}

// Guard Clause
void AMyActor::Interact(AActor* Target)
{
    if (!IsValid(Target)) return;
    if (Target == this) return;
    if (!Target->GetClass()->ImplementsInterface(UInteractable::StaticClass())) return;

    IInteractable::Execute_Interact(Target, this);
}
```

Guard Clause의 핵심은 "무조건 `return`"이 아니라 "Invalid Path를 먼저 종료"하는 것이다. Loop 안에서는 `continue`가 더 적합하다.

```cpp
for (AActor* Actor : Actors)
{
    if (!IsValid(Actor)) continue;
    Process(Actor);
}
```

## 선택 기준

### Local Pointer / 짧은 참조
함수 Parameter나 Local Variable처럼 짧게 쓰고 GC의 지속적인 추적이 필요 없다면, 상황에 맞게 `nullptr` 체크(일반 C++ 객체) 또는 `IsValid`(UObject 계열, 검색 결과 등 Optional한 참조) 중 선택한다.

### Persistent UObject Reference
`UPROPERTY TObjectPtr`로 지속 보관하는 필수 Dependency라면, 매번 `IsValid`로 방어하기보다 애초에 구성이 맞는지(`ensureMsgf` 등)를 확인하는 것이 근본 원인을 드러내는 데 낫다.

### Weak Reference
`TWeakObjectPtr`로 대상을 참조한다면, 그 자체로는 아무것도 보장하지 않으므로 사용하는 매 순간 `Get()`/`IsValid()`로 실제 생존 여부를 확인해야 한다.

## 예제: Overlap Callback

```cpp
void AMyActor::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (!IsValid(OtherActor)) return;       // UObject Lifecycle validity
    if (OtherActor == this) return;          // Domain 조건
    if (!OtherActor->GetClass()->ImplementsInterface(UInteractable::StaticClass())) return; // Capability 조건

    IInteractable::Execute_Interact(OtherActor, this);
}
```

세 조건은 성격이 전부 다르다 — 이들을 하나로 뭉쳐 "Null Check"라고 부르지 않는다.

## 주의할 점

- `IsValid()`를 "Unreal용 nullptr"로만 이해해서 Lifecycle 의미를 놓치는 것.
- 필수 Dependency에도 습관적으로 `IsValid` 방어 코드를 붙여서 구성 오류를 발견할 기회를 놓치는 것.
- `UPROPERTY TObjectPtr`의 Strong Reference가 있으니 대상이 항상 유효하다고 가정하는 것.
- Guard Clause를 무조건 `return`으로만 쓰다가 Loop 안에서 `continue`가 더 적합한 상황을 놓치는 것.

## 정리

`nullptr`은 포인터 값 검사, `IsValid`는 UObject Lifecycle상 사용 가능 여부 검사로 서로 다른 질문에 답하며, Strong/Weak Reference 선택과 Validity 확인도 별개의 축이다. Guard Clause는 이런 검사들을 함수 초반에 모아 정상 경로를 평탄하게 만드는 Control Flow Pattern이며, 핵심은 "무조건 return"이 아니라 "Invalid Path를 먼저 종료"하는 것이다.

## 관련 문서

- [Pointer와 Reference](../../../07/TIL/2026-07-13/Pointer와%20Reference.md)
- [Cast<>를 통한 Actor 타입 검사](Cast를%20통한%20Actor%20타입%20검사.md)

## 참고 자료

- [Epic Games - IsValid](https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/Utilities/IsValid)
