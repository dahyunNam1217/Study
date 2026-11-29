# Blueprint 요소별 C++ 전환: Component / Event / Interface / Construction Script / 역할 분리

## 연결되는 개념

`Blueprint를 C++로 변환하는 사고방식`에서 변환 전에 **책임 / 호출 주체 / 상태 소유자 / Network Boundary**를 확인하는 기준을 정리했고, `Blueprint 실행 흐름 → C++ Control Flow`에서는 하나의 Graph를 C++ 제어 흐름으로 재구성하는 방법을 다뤘다.

Blueprint의 Component, Event, Interface, Construction Script를 C++로 옮길 때는 노드 이름을 그대로 대응시키기보다 원래 역할을 먼저 확인해야 한다.

```text
Blueprint 요소 확인
        ↓
"이 요소가 실제로 무슨 역할을 하는가?"
        ↓
C++ 표현 선택
        ↓
Blueprint Child에 남길 부분 결정
        ↓
동일 동작 검증
```

## Blueprint Component → C++ Native Component

Blueprint의 Components Panel에서 추가한 Component 중 **모든 파생 클래스가 공통으로 가져야 하는 구조**라면 Native Default Component로 옮기는 것을 검토할 수 있다.

```cpp
AMyCharacter::AMyCharacter()
{
    WeaponMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("WeaponMesh")
        );

    WeaponMesh->SetupAttachment(GetMesh());
}
```

여기서 중요한 것은 Component의 이름을 같게 만드는 것보다 먼저 **Component 생성 책임을 어디에 둘 것인지 결정하는 것**이다.

```text
기존
BP Child가 Component 생성

전환 후
C++ Parent가 Native Component 생성
BP Child가 Asset / Transform / Tuning 담당
```

Native Component를 추가했다고 기존 Blueprint Component가 자동으로 같은 객체로 변환되거나, 기존 설정이 자동 이전된다고 가정하면 안 된다.

따라서 전환 과정은 다음처럼 진행한다.

```text
1. 기존 BP Components Tree 확인
2. C++ Parent에 필요한 Native Component 생성
3. Blueprint Child Reparent/Compile
4. Native Component와 기존 BP Component가 중복되는지 확인
5. 기존 BP Component의 참조/Asset/Transform/Collision 설정 확인
6. 하나의 생성 책임만 남김
```

### 확인 항목

```text
[ ] Root / Attachment 구조가 동일한가?
[ ] Mesh / Material 등의 Asset 설정은 어디에 남길 것인가?
[ ] Collision 설정이 유지되는가?
[ ] Blueprint Graph가 기존 BP Component를 참조하는가?
[ ] 같은 역할의 Component가 2개 남지 않았는가?
```

## Blueprint Event는 C++에서 무엇이 되는가

가장 중요한 수정점이다.

**Custom Event → Delegate**는 1:1 대응 관계가 아니다.

Blueprint에서 Event처럼 보이는 요소는 의미에 따라 여러 C++ 구조로 바뀔 수 있다.

### Decision Table

| Blueprint에서의 의미 | C++ 후보 | 판단 기준 |
|---|---|---|
| `BeginPlay`, `Tick`, `EndPlay` | Virtual Function Override | Engine Lifecycle이 호출 |
| `OnComponentBeginOverlap` 반응 | Delegate Callback + Binding | Component Delegate가 호출 |
| 내부에서 직접 호출하는 Custom Event | 일반 Member Function | 호출자가 명확한 1:1 실행 |
| `Run on Server` Custom Event | Server RPC | Client → Server 실행 필요 |
| `Run on Owning Client` Custom Event | Client RPC | Server → Owner Client 실행 필요 |
| `Multicast` Custom Event | NetMulticast RPC | Server가 여러 Client에 transient event 전달 |
| 여러 Listener에게 상태 변화를 알림 | Multicast Delegate / Event Dispatcher | 발행자가 Listener를 몰라도 됨 |
| Blueprint에서 파생 Class마다 구현을 다르게 함 | `BlueprintNativeEvent` / `BlueprintImplementableEvent` 후보 | Override Point가 필요 |

즉 먼저 물어야 한다.

```text
누가 호출하는가?
몇 명이 반응하는가?
Network를 넘는가?
파생 Blueprint에서 Override해야 하는가?
```

### 일반 함수가 맞는 경우

```text
Custom Event: ResetWeapon
호출처: 같은 객체 내부 한 곳
Network: 없음
Listener: 없음
```

이면:

```cpp
void AMyCharacter::ResetWeapon()
{
}
```

만으로 충분할 수 있다.

### Delegate가 맞는 경우

"체력이 변경되었음을 여러 객체가 듣는다"처럼 발행자가 Listener를 알 필요가 없다면 Delegate가 적합하다.

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnHealthChanged,
    float,
    NewHealth
);

UPROPERTY(BlueprintAssignable)
FOnHealthChanged OnHealthChanged;
```

```cpp
OnHealthChanged.Broadcast(CurrentHealth);
```

이 구조는 Blueprint의 **Event Dispatcher**와 의미가 가깝다.

Epic 문서도 Event Dispatcher를 여러 Listener가 Bind해서 발행 시 각각 반응하는 통신 방식으로 설명한다.

> 참고:  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/event-dispatchers-in-unreal-engine

### RPC가 맞는 경우

Blueprint Custom Event가 Replication 설정을 가지고 있었다면 C++에서도 그 Network 의미를 유지해야 한다.

```cpp
UFUNCTION(Server, Reliable)
void ServerInteract();
```

Blueprint의 Replicated Custom Event와 C++ RPC는 같은 Server/Client/NetMulticast 실행 모델을 사용한다.

클라이언트가 Server RPC를 보내려면 해당 복제 Actor를 소유하는 연결에서 호출해야 한다. 컴포넌트의 RPC라면 컴포넌트도 복제 대상이어야 한다. 서버가 호출한 NetMulticast의 원격 수신 범위에는 Actor의 relevancy가 적용된다.

> 참고:  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine

## Blueprint Interface → C++ Interface

Blueprint Interface와 C++ Unreal Interface는 모두 서로 다른 Class들이 공통된 기능 계약을 가지게 하는 데 사용할 수 있다.

Blueprint Interface:

```text
BPI_Savable
├─ GetID
└─ ChangeState
```

C++에서는:

```cpp
UINTERFACE(Blueprintable)
class UMySavableState : public UInterface
{
    GENERATED_BODY()
};

class IMySavableState
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    FString GetID() const;

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    void ChangeState();
};
```

처럼 정의할 수 있다.

하지만 "`BPI 이름과 함수 Signature를 같게 만들면 기존 구현이 자동으로 C++ Interface로 이전된다`"고 생각하면 안 된다.

### 전환 시 확인해야 할 것

```text
1. 기존 BPI를 구현하는 Blueprint Class 목록
2. BPI 함수의 Input / Output Signature
3. 각 Blueprint의 실제 구현 내용
4. 기존 Interface Message 호출 지점
5. C++ Interface 추가 후 각 구현 Class의 Interface 설정
6. C++ 호출부에서 Execute_ 경로가 필요한지
7. 기존 BPI Asset을 제거할 수 있는지
```

Epic 공식 문서 기준으로 Blueprint가 구현 가능한 C++ Interface를 만들려면 Interface를 Blueprint에서 사용할 수 있도록 노출하고, Interface Function도 `BlueprintNativeEvent` 또는 `BlueprintImplementableEvent` 형태를 사용해야 한다.

또 Blueprint가 구현한 C++ Interface 함수는 C++에서 단순 `Cast<>`만으로 처리하면 안 되는 경우가 있으므로 `Execute_` Wrapper를 사용하는 호출 경로가 중요하다.

```cpp
if (Target &&
    Target->GetClass()->ImplementsInterface(
        UMySavableState::StaticClass()
    ))
{
    IMySavableState::Execute_ChangeState(Target);
}
```

> 참고:  
> https://dev.epicgames.com/documentation/unreal-engine/interfaces-in-unreal-engine

### BlueprintNativeEvent를 선택하는 경우

C++ 기본 구현을 제공하면서 Blueprint가 필요하면 Override하게 하고 싶다면:

```cpp
UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
void ChangeState();
```

```cpp
void AMyActor::ChangeState_Implementation()
{
    // C++ 기본 구현
}
```

형태를 사용할 수 있다.

반대로 C++ 기본 구현이 필요 없는 순수 Blueprint Override Point라면 `BlueprintImplementableEvent`가 후보가 될 수 있다.

## Construction Script → OnConstruction이라고 바로 결정하지 않는다

Blueprint Construction Script는 Actor Construction 과정에서 실행되는 Graph이고, C++의 `OnConstruction()`은 같은 Construction 단계에서 사용자 로직을 작성하는 대표적인 Hook이다.

```cpp
void AMyActor::OnConstruction(
    const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    MeshComponent->SetRelativeScale3D(
        FVector(Size)
    );
}
```

하지만 "`Construction Script Node를 발견하면 전부 OnConstruction으로 복사`"하는 것이 목적은 아니다.

기존 Graph의 실제 의도를 다시 확인해야 한다.

### Editor에서 변경 즉시 결과가 보여야 함

```text
Size 변경
→ Mesh Scale 즉시 갱신
```

→ `OnConstruction`에 적합

### Gameplay 시작 시 한 번만 필요한 작업

```text
Timer 시작
Runtime Delegate Binding
Server Gameplay 상태 초기화
```

→ `BeginPlay` 또는 별도 Runtime 초기화가 더 적합할 수 있음

### Construction에서 하면 위험한 Side Effect

```text
Save 기록
점수 증가
외부 Actor에 누적 등록
Gameplay 보상 지급
```

Construction은 Editor에서 여러 번 실행될 수 있기 때문에 반복 실행으로 상태가 누적되는 작업은 피해야 한다.

즉:

```text
Construction Script → OnConstruction
```

은 "`실행 시점의 의미가 같아야 할 때`"의 대응이지 기계적인 Migration Rule이 아니다.

## C++와 Blueprint 역할을 다시 나눈다

변환의 마지막 단계는 "`무엇을 C++로 옮겼는가`"가 아니라 **어느 계층이 무엇을 소유하게 되었는가**를 확인하는 것이다.

예:

```text
전환 전

BP_MyCharacter
├─ 핵심 Component 생성
├─ Gameplay State
├─ Custom Event
├─ Network Event
├─ Asset 연결
├─ Effect
└─ 수치 튜닝
```

전환 후:

```text
AMyCharacter / Components (C++)
├─ 필수 Native Component
├─ Gameplay State
├─ RPC / Authority Logic
├─ 공통 함수
└─ Blueprint용 API

BP_MyCharacter
├─ Mesh / Animation / Sound Asset
├─ FX
├─ Character별 Default Value
└─ C++ API를 이용한 Variation
```

Epic의 Blueprint/C++ 가이드도 C++와 Blueprint를 혼합해 사용하며, 복잡한 기반 로직을 C++로 이동시키되 Blueprint가 Content와 조정을 담당할 수 있는 API를 제공하는 형태를 설명한다.

> 참고:  
> https://dev.epicgames.com/documentation/unreal-engine/exposing-cplusplus-to-blueprints-visual-scripting-in-unreal-engine

## 선택 기준 정리

Blueprint 요소 하나를 발견했을 때 다음 순서로 판단한다.

```text
[Component]
모든 파생 Class에 필수인가?
→ Yes: Native Default Component 후보
→ No : BP Variation으로 남길지 검토

[Event]
Engine이 호출하는가?
→ Override

Delegate가 호출하는가?
→ Callback

직접 한 곳에서 호출하는가?
→ 일반 Function

Network를 넘는가?
→ RPC

여러 Listener에게 알리는가?
→ Delegate / Event Dispatcher

파생 BP가 구현해야 하는 Hook인가?
→ BlueprintNativeEvent / BlueprintImplementableEvent 검토

[Interface]
여러 unrelated Type이 같은 Capability를 가져야 하는가?
→ Unreal Interface 후보
→ 기존 BPI 구현/호출부를 모두 Migration 검증

[Construction Script]
Editor Construction 결과가 필요한가?
→ OnConstruction

Runtime Gameplay 초기화인가?
→ BeginPlay/별도 초기화

[마지막]
C++가 가져갈 책임과
Blueprint에 남길 Content/Tuning을 다시 나눈다.
```

## 전환 후 검증 체크리스트

### Component

```text
[ ] 동일 역할 Component 중복 없음
[ ] Root / Attachment 동일
[ ] Collision 설정 확인
[ ] Blueprint 참조 끊김 없음
```

### Event

```text
[ ] 기존 Event의 호출 주체를 보존했는가?
[ ] RPC라면 실행 Machine이 동일한가?
[ ] Delegate라면 Listener 수와 Binding 시점이 맞는가?
```

### Interface

```text
[ ] 모든 구현 Class를 다시 확인했는가?
[ ] 모든 호출부를 새 Interface로 변경했는가?
[ ] Blueprint 구현 대상은 Execute_ 호출 경로를 검증했는가?
```

### Construction

```text
[ ] Editor에서 기존과 같은 결과를 보여주는가?
[ ] Construction 반복으로 Side Effect가 누적되지 않는가?
```

### 전체

```text
[ ] C++로 옮길 필요가 없는 Asset/Tuning까지 이동시키지 않았는가?
[ ] 변환 전/후 Gameplay 결과가 동일한가?
[ ] Server/Client 실행 위치가 동일한가?
```

## 정리

- Blueprint Component를 Native Component로 옮길 때 핵심은 이름 일치가 아니라 **생성 책임과 기존 BP 설정/참조를 안전하게 Migration하는 것**이다.
- Custom Event는 Delegate와 1:1 대응하지 않는다. 일반 함수, RPC, Delegate 발행, Override Event 등 원래 의미에 맞는 구조를 선택해야 한다.
- Event Dispatcher의 의미가 여러 Listener에게 알리는 것이라면 C++ Multicast Delegate가 대응 후보가 된다.
- Blueprint Interface를 C++ Interface로 바꿀 때 기존 구현이 자동 이전된다고 가정하지 않고 구현 Class와 호출부를 모두 검증한다.

## 관련 개념

- [Blueprint를 C++로 변환하는 사고방식](Blueprint를%20C++로%20변환하는%20사고방식.md)
- [Blueprint 실행 흐름 → C++ Control Flow](Blueprint%20실행%20흐름%20to%20C++%20Control%20Flow.md)
- [CreateDefaultSubobject](../../../08/TIL/2026-08-28/CreateDefaultSubobject%EC%99%80%20Native%20Component.md)
- [C++ Component와 Blueprint Component 중복](../../../08/TIL/2026-08-31/C++%20Component%EC%99%80%20Blueprint%20Component%20%EC%A4%91%EB%B3%B5.md)
- [Unreal Delegate](../2026-07-31/Unreal%20Delegate의%20기본%20구조.md)
- [Unreal Interface](../../../08/TIL/2026-08-07/Unreal_Interface_%ED%95%84%EC%9A%94%EC%84%B1%EB%B6%80%ED%84%B0_%EC%8B%A4%EC%A0%84_%EC%84%A4%EA%B3%84%EA%B9%8C%EC%A7%80.md)
- [Actor Lifecycle](../../../08/TIL/2026-08-24/Actor%20Lifecycle.md)
- RPC

## 추가로 확인할 내용

- 실제 BPI → C++ Interface Migration 한 건을 선택해 구현 Class/호출부 변경 목록 기록
- Blueprint Replicated Custom Event를 C++ RPC로 옮긴 뒤 Server/Client 로그 비교
- Native Component 전환 전후 Components Tree 스크린샷 비교
