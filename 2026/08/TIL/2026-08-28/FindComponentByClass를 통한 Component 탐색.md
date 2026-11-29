# FindComponentByClass를 통한 Component 탐색

## 궁금했던 점

`WeaponComponent`가 Owner Actor의 `StateComponent`를 써야 하는데 아직 그 참조를 갖고 있지 않을 때, Owner의 정확한 Class를 몰라도 특정 Component를 찾을 수 있는 방법이 필요했다.

## 개념과 동작 방식

`AActor::FindComponentByClass<T>()`는 Actor의 Component 목록을 검색해서 **지정한 타입의 첫 번째 Component**를 반환한다. 찾지 못하면 `nullptr`이다.

```cpp
UDMStateComponent* StateComponent = GetOwner()->FindComponentByClass<UDMStateComponent>();
```

중요한 두 가지: (1) 없을 수 있다, (2) 같은 타입이 여러 개면 그중 하나만 얻는다.

## 코드 예시

```cpp
void UDMWeaponComponent::BeginPlay()
{
    Super::BeginPlay();

    AActor* Owner = GetOwner();
    if (!Owner) return;

    StateComponent = Owner->FindComponentByClass<UDMStateComponent>();
}
```

이 방식의 장점은 `WeaponComponent`가 Owner의 정확한 Class(`ADMPlayerCharacter` 등)에 의존하지 않는다는 것이다. 다음처럼 Cast로 구체 Class를 직접 지정하면 재사용 범위가 그 Class 하나로 좁아진다.

```cpp
ADMPlayerCharacter* Character = Cast<ADMPlayerCharacter>(GetOwner());
if (Character)
{
    StateComponent = Character->GetStateComponent(); // ADMPlayerCharacter 전용
}
```

## 판단 기준: 멤버 참조와의 차이

이미 참조가 있는 클래스 내부에서는 다시 탐색할 이유가 없다.

```cpp
HealthComponent->ApplyDamage(10.0f); // 이미 멤버로 들고 있다면 그대로 사용
```

`FindComponentByClass`가 적합한 상황: Component 내부에서 Owner의 다른 Component를 처음 찾을 때, 외부 Actor가 Target의 기능 보유 여부만 확인할 때, C++ 멤버로 직접 보관하지 않은 Component를 탐색할 때. 반대로 "이 Component가 반드시 존재하고, Owner 구조가 이미 명확하며, 자주 접근한다"면 직접 참조가 더 명확하다.

같은 타입 Component가 여러 개 있을 수 있다면 이 API 하나만으로는 어떤 것을 골랐는지 의도가 불명확해진다. 이 경우 `GetComponents(OutComponents)`(전부 조회), 명시적 Property 참조, Tag/Identifier 중 하나를 검토한다.

타입별 조회에는 예를 들어 `TArray<UDMStateComponent*> Components;`를 준비하고 `Owner->GetComponents(Components);`를 호출한다. 인자가 없는 `GetComponents()`는 Actor의 컴포넌트 집합을 반환한다.

## Repeated Search 비용

`FindComponentByClass`는 매번 Component Array를 검색한다. `TickComponent`에서 매 프레임 호출하는 것은 불필요한 반복 탐색이므로, 반복적으로 필요하다면 `BeginPlay`에서 한 번 찾아 캐싱한다. 다만 "느리니까 무조건 캐싱해야 한다"고 단정할 필요는 없다 — 가끔 일어나는 일회성 탐색은 그대로 써도 되고, 매 Tick 반복 탐색이라면 대부분 구조 자체를 다시 볼 가치가 있다.

```cpp
void UDMWeaponComponent::BeginPlay()
{
    Super::BeginPlay();
    AActor* Owner = GetOwner();
    StateComponent = Owner ? Owner->FindComponentByClass<UDMStateComponent>() : nullptr;
    if (!ensureMsgf(StateComponent, TEXT("StateComponent is required"))) return;
}
```

## 사용 판단

1. 이미 직접 참조가 있는가? → Yes면 그것을 쓴다.
2. 정확한 Actor 타입보다 특정 기능 보유 여부가 중요한가? → Yes면 `FindComponentByClass` 후보.
3. 같은 타입이 여러 개 존재할 수 있는가? → Yes면 `GetComponents(OutComponents)`나 Tag 등 다른 방법을 검토.
4. 반복적으로 쓰는가? → Yes면 초기화 시 한 번 찾아 캐싱.
5. 필수 의존성인가? → Yes면 `ensureMsgf`로 누락을 드러낸 뒤 실패 분기에서 반환한다. `ensureMsgf` 자체가 실행을 중단하지는 않는다, 선택적이라면 `nullptr`을 정상 상태로 처리한다.

```cpp
AActor* Owner = GetOwner();
StateComponent = Owner ? Owner->FindComponentByClass<UDMStateComponent>() : nullptr;
if (!ensureMsgf(StateComponent, TEXT("WeaponComponent requires StateComponent"))) return;
```

## 정리

`FindComponentByClass<T>()`는 Owner의 정확한 Class를 몰라도 "이 기능(Component)을 가지고 있는가"만으로 상호작용할 수 있게 해주지만, 첫 번째 하나만 반환하고 찾지 못하면 `nullptr`이라는 것을 항상 전제해야 한다. 반복 호출이 필요하면 캐싱을, 필수 의존성이면 `ensure`로 구성 오류를 드러내는 것이 안전하다.

## 관련 문서

- [ActorComponent와 Component Architecture](../2026-08-26/ActorComponent와%20Component%20Architecture.md)
- [Component 기반 책임 분리](../2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/AActor/FindComponentByClass
