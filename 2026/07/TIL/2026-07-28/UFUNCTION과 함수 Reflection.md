# UFUNCTION과 함수 Reflection

## 궁금했던 점

`UFUNCTION`을 "Blueprint에 함수를 노출하는 매크로" 하나로 보다가, `ChangeState_Implementation` 오타로 `C3668`을 겪으면서 실제로는 Specifier마다 다른 호출 정책(Blueprint 노출, RPC, Dynamic Delegate)을 부여한다는 것을 확인했다.

## 개념과 동작 방식

`UFUNCTION`은 해당 함수를 Unreal의 reflected function system에 등록하고, Specifier에 따라 여러 Engine 기능과 연결한다.

```text
BlueprintCallable / BlueprintPure
BlueprintNativeEvent / BlueprintImplementableEvent
Server / Client / NetMulticast
```

`BlueprintCallable`은 C++ 함수를 Blueprint Graph에서 호출 가능한 Node로 노출한다. State를 Blueprint가 직접 `Set`하게 하기보다, `BlueprintReadOnly` 변수 + `BlueprintCallable` 함수 조합으로 API를 통해서만 바꾸게 하면 C++의 Validation/Invariant를 유지하기 쉽다.

```cpp
UPROPERTY(BlueprintReadOnly)
float CurrentHealth;

UFUNCTION(BlueprintCallable)
void ApplyDamage(float Amount);
```

`BlueprintNativeEvent`는 Native `_Implementation`을 Default로 제공하고 Blueprint에서 Override할 수 있다.

```cpp
UFUNCTION(BlueprintNativeEvent)
void ChangeState(bool bIsSaved);

void AMyPickUp::ChangeState_Implementation(bool bIsSaved)
{
    // Native default
}
```

기본 Dispatch는 "Blueprint Override가 없으면 Native `_Implementation`이 호출된다"는 구조지만, **Blueprint Override가 있다고 Native 구현이 절대 실행되지 않는 것은 아니다.** Blueprint Override 안에서 "Add Call to Parent Function"을 쓰면 Parent의 Native Implementation을 명시적으로 호출할 수 있다.

```text
Override 없음           → Native _Implementation
Override 있음           → Blueprint Implementation
BP에서 Parent 호출 추가  → Native Parent Implementation도 실행 가능
```

## 코드 예시

```cpp
// Interface
UFUNCTION(BlueprintNativeEvent)
void ChangeState(bool bIsSaved);

// 구현 Class
virtual void ChangeState_Implementation(bool bIsSaved) override;

// .cpp
void AMyPickUp::ChangeState_Implementation(bool bIsSaved)
{
    if (bIsSaved)
    {
        Destroy();
    }
}
```

이 구조에서 실제로 중요한 것은 `_Implementation` Naming Convention과 Signature가 정확히 일치하는 것이다.

```text
ChangeState → UHT Generated Dispatch → ChangeState_Implementation
```

`ChangeState_ImpleDmentation`처럼 이름이 잘못되면 Compiler가 Base에서 Override할 동일 Signature를 찾지 못해 `C3668`("override로 표시했지만 실제 Base Virtual Function과 일치하지 않음")이 발생한다. 이때는 Function Name, `_Implementation` 철자, Parameter Type, Return Type, `const`, Interface 선언을 순서대로 확인한다 — 오류 코드를 외우는 것이 아니라 Generated Event Contract의 Signature를 역추적하는 것이다.

`BlueprintImplementableEvent`는 C++ Default Implementation 없이 Blueprint가 구현하는 Extension Point다.

```cpp
UFUNCTION(BlueprintImplementableEvent)
void PlayCollectedEffect();
```

Blueprint가 구현하지 않았다면 호출해도 추가 동작이 없을 수 있다. C++ Gameplay Rule(Collect 완료 판정)과 Blueprint Presentation Hook(Effect/Sound/Animation)을 분리하는 데 쓸 수 있다.

## 언제 사용하는가

### BlueprintNativeEvent vs BlueprintImplementableEvent

| 항목 | BlueprintNativeEvent | BlueprintImplementableEvent |
|---|---|---|
| C++ Default | O | X |
| BP Override | O | O |
| `_Implementation` | O | X |
| BP에서 Parent Native Call | 가능 | Native Default 없음 |
| 적합한 용도 | Native Default + BP Extension | BP 전용 Presentation Hook |

Native 쪽에서 기본 동작을 반드시 제공해야 하고 Blueprint가 필요시 재정의만 하면 되는 경우 `BlueprintNativeEvent`, C++에 기본 동작 자체가 없고 순전히 Blueprint가 채워야 하는 경우 `BlueprintImplementableEvent`.

### RPC와 연결하는 경우
```cpp
UFUNCTION(Server, Reliable)
void ServerFire();
```
클라이언트가 Server RPC를 호출할 때는 복제 대상 Actor의 소유 연결이 호출 클라이언트와 일치해야 한다. Relevancy는 서버가 어떤 클라이언트에 Actor를 복제하는지에 관한 조건이며, 호출자의 소유 연결을 대신하지 않는다.

### Dynamic Delegate와 연결하는 경우
```cpp
UFUNCTION()
void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                   bool bFromSweep, const FHitResult& SweepResult);

OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &AMyActor::HandleOverlap);
```
콜백 선언과 바인딩을 보여 주는 발췌다. Dynamic Delegate의 `AddDynamic()`은 `UFUNCTION` 기반 reflected member function을 요구한다. Native Delegate의 `AddUObject`/`AddLambda`와는 별도 Binding 방식으로 구분한다.

### UFUNCTION을 붙일지 판단하는 기준
- 필요할 수 있음: Blueprint 호출/Override, RPC, Dynamic Delegate Callback, Reflection 기반 Invoke/Metadata가 필요한 경우.
- 일반 C++ Function으로 충분: Private Helper, 단순 내부 계산, Reflection과 무관한 Native Logic.

모든 Member Function에 `UFUNCTION()`을 붙이지 않는다. Reflection에 등록하면 Engine 기능을 얻는 대신 Generated Code/Metadata 대상이 되므로, 필요한 API Surface만 노출한다.

## 헷갈리기 쉬운 부분

- Blueprint Override가 있으면 Native `_Implementation`이 절대 실행되지 않는다고 단정하는 것 — "Add Call to Parent Function"으로 여전히 호출 가능하다.
- `_Implementation` 이름의 철자나 Signature(Parameter Type, `const` 등)를 잘못 맞춰서 `C3668`을 만나는 것.
- `UFUNCTION(Server)`가 붙었으니 무조건 서버에서 실행된다고 가정하고 Ownership/Relevancy 조건을 확인하지 않는 것.
- Native Delegate Binding(`AddUObject`)과 Dynamic Delegate Binding(`AddDynamic`)에 어떤 함수가 필요한지 구분하지 않는 것 — 후자는 `UFUNCTION`이 반드시 필요하다.
- 모든 함수에 습관적으로 `UFUNCTION()`을 붙이는 것.

## 프로젝트 메모

BP `ChangeState` Override에서 Parent Function 호출 전/후 로그 비교, `_Implementation` Signature를 일부러 바꿔서 Compiler Error를 재현하는 것, 일반 Native Function과 UFUNCTION의 Blueprint 노출 차이는 아직 직접 확인하지 않았다.

## 정리

`UFUNCTION`은 함수를 Reflection/Function System에 등록하고 Specifier에 따라 Blueprint, RPC, Dynamic Delegate와 연결하는 진입점이다. `BlueprintNativeEvent`는 Native Default + BP Override(+ Parent 호출 가능)를, `BlueprintImplementableEvent`는 BP 전용 Extension Point를 제공하며, `_Implementation` Signature 불일치가 `C3668`의 대표적인 원인이라는 것이 핵심이다.

## 관련 문서

- [Unreal Reflection System](../2026-07-27/Unreal%20Reflection%20System.md)
- [C++ 상속과 다형성](../2026-07-17/C++%20상속과%20다형성.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/ufunctions-in-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/exposing-gameplay-elements-to-blueprints-visual-scripting-in-unreal-engine
