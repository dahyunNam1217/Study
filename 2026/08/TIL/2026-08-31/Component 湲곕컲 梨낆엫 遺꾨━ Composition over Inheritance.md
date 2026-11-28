# Component 기반 책임 분리: Composition over Inheritance

## 공부하게 된 이유

[ActorComponent와 Component Architecture](../2026-08-26/ActorComponent와%20Component%20Architecture.md)에서 Component를 Actor의 재사용 가능한 기능 단위로 정리했다. 이를 바탕으로 Health, State, Weapon 같은 기능을 어떤 기준으로 나눌지 정리했다. 처음에는 "C++이 단일 상속만 지원해서 Component를 쓴다"고 적었는데, C++은 다중 상속을 지원한다. 이유는 다른 데 있었다.

## 상속과 조합

Composition over Inheritance는 "상속을 쓰지 말라"가 아니다. **객체의 종류(is-a)는 상속으로, 선택적으로 조합하는 기능(has-a)은 Component로** 표현한다는 기준이다.

```text
상속   ACharacter → ADMCharacterBase → ADMPlayerCharacter / ADMEnemyCharacter
조합   ADMPlayerCharacter ─ HealthComponent, StateComponent, WeaponComponent, TeamComponent
```

## 상속만으로는 왜 부족한가

체력과 무기를 상속으로 표현하면 기능 조합마다 클래스가 생긴다.

```text
AHealthyCharacter, AArmedCharacter, AHealthyArmedCharacter, AHealthyArmedStunnableCharacter ...
```

다중 상속을 써도 어느 부모가 상태를 소유하는지 추적하기 어렵고, 부모 간 책임이 섞이고, Unreal의 `UCLASS` 구조는 일반 C++ 다중 상속과 같게 다룰 수 없고, 에디터·런타임에서 기능을 골라 붙이기도 어렵다. Unreal에서는 UObject 계열 부모 하나를 중심으로 계층을 만들고, 여러 역할은 `UActorComponent`와 Interface로 조합한다. Component의 장점은 **기능을 독립된 상태와 로직 단위로 만들어 필요한 Actor에 골라 붙이는 것**이다.

## 기능별 책임

| Component | 책임 |
|---|---|
| `UDMHealthComponent` | 체력 보유, 피해 반영, 사망 조건, 변경 알림 |
| `UDMStateComponent` | 스턴·사망·무적 등 상태 보유, 행동 가능 여부 판단, 변경 알림 |
| `UDMWeaponComponent` | 무기 상태, 공격 요청, 무기 교체, 공격 쿨다운 |

플레이어와 적이 모두 체력을 가진다면 Actor 상속 계층과 상관없이 HealthComponent를 재사용한다. 이름보다 **누가 어떤 상태를 소유하는지가 분명해야 한다.**

## Component끼리의 관계

나눴다고 관계가 사라지지는 않는다. 무기는 공격 전에 상태를 확인해야 한다.

```cpp
void UDMWeaponComponent::BeginPlay()
{
    Super::BeginPlay();
    StateComponent = GetOwner()->FindComponentByClass<UDMStateComponent>();
}

void UDMWeaponComponent::Attack()
{
    if (StateComponent && !StateComponent->CanAttack())
    {
        return;
    }

    // 공격 처리
}
```

여기서 먼저 정할 것은 **이 의존성이 필수인가 선택인가**다. 필수인데 `nullptr`이면 조용히 기능을 건너뛰는 코드는 잘못 구성된 Actor를 숨긴다. 필수라면 초기화 때 한 번 찾고 `ensure`나 로그로 구성 오류를 드러내고, 선택이라면 `nullptr`을 정상 상태로 처리한다.

## 분리 기준

| 질문 | 분리할 근거 |
|---|---|
| 여러 Actor가 쓰는가 | 플레이어만이 아니라 적, 파괴 가능한 상자도 쓴다면 강함 |
| Actor마다 골라 붙이는가 | 상자는 Health만, 플레이어는 Health·State·Weapon |
| 상태 소유가 독립적인가 | Health는 체력, State는 게임 상태, Weapon은 무기 상태 |
| 바뀌는 이유가 다른가 | 체력 규칙을 바꿀 때 무기 코드까지 고쳐야 한다면 경계가 잘못됨 |
| 나눈 뒤 의존성이 늘지 않는가 | `A → B → C → D`처럼 얽히면 Interface, Delegate, 상위 조정자, Gameplay Tag 질의로 직접 의존을 줄임 |

반대로 한 Actor만 쓰고 재사용 가능성이 없거나, Actor 본체와 강하게 묶여 독립된 책임이 없거나, 나누면 Component끼리 계속 서로를 찾아야 하거나, 데이터 흐름이 더 따라가기 어려워진다면 나누지 않는 편이 단순하다. "나중에 쓸 것 같으니 일단 Component"는 기준이 아니다.

Don't Melt에서 이 기준을 다시 쓴 것은 8천 줄이 넘은 GameMode를 정리할 때였다. 리스폰 수명주기는 독립된 상태와 타이머를 갖고 바뀌는 이유도 달라서 `UDMRespawnCoordinator`로 분리했다.

## 정리

- Component를 쓰는 이유는 C++의 상속 제한이 아니다. C++은 다중 상속을 지원한다.
- 종류는 상속으로, 선택적인 기능은 Component로 조합한다.
- Component 간 의존성은 필수인지 선택인지 먼저 정하고, 필수면 누락을 드러낸다.
- 나누는 기준은 독립된 책임, 재사용, 선택적 조합, 그리고 나눈 뒤 의존성이 더 분명해지는가다.

## 관련 문서

- [FindComponentByClass를 통한 Component 탐색](../2026-08-28/FindComponentByClass를%20통한%20Component%20탐색.md)
- [C++ 상속과 다형성](../../../07/TIL/2026-07-17/C++%20상속과%20다형성.md)
- [Unreal Interface: 필요성부터 실전 설계까지](../2026-08-07/Unreal_Interface_%ED%95%84%EC%9A%94%EC%84%B1%EB%B6%80%ED%84%B0_%EC%8B%A4%EC%A0%84_%EC%84%A4%EA%B3%84%EA%B9%8C%EC%A7%80.md)
