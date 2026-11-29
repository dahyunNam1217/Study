# Component 기반 책임 분리: Composition over Inheritance

## 연결되는 개념

`ActorComponent와 Component Architecture`에서 Component를 `Ownership / Registration / Attachment` 관점으로 나누고, Component가 Actor의 재사용 가능한 기능 단위라는 점을 정리했다. 이를 바탕으로 `HealthComponent`, `StateComponent`, `WeaponComponent`처럼 기능을 어떤 기준으로 분리할지 정리했다.

## 개념과 원리

Composition over Inheritance는 "`상속을 사용하면 안 된다`"는 규칙이 아니다.

핵심은:

```text
객체의 종류(Is-A)를 표현하는 데는 상속을 사용하고,
선택적으로 조합되는 기능(Has-A)은 Composition을 우선 검토한다.
```

는 설계 기준에 가깝다.

```text
상속
ACharacter
  └─ ADMCharacterBase
       ├─ ADMPlayerCharacter
       └─ ADMEnemyCharacter

조합
ADMPlayerCharacter
├─ UDMHealthComponent
├─ UDMStateComponent
├─ UDMWeaponComponent
└─ UDMTeamComponent
```

여기서 `ADMPlayerCharacter is a ADMCharacterBase`는 상속 관계이고,

```text
ADMPlayerCharacter has a HealthComponent
```

는 Composition 관계다.

## 왜 상속만으로는 한계가 있는가

기존 문서에서는 C++ 자체가 단일 상속만 지원하는 것처럼 정리했지만 이는 잘못된 이해다.

**C++은 다중 상속을 지원한다.**

다만 Unreal의 `UCLASS` 기반 객체를 설계할 때는 일반적으로 하나의 UObject 계열 Superclass를 중심으로 클래스 계층을 만들고, 여러 역할을 조합해야 할 때 `UActorComponent`나 Unreal Interface를 활용하는 구조가 자주 사용된다.

문제의 핵심은 "다중 상속이 불가능해서 Component를 쓴다"가 아니다.

예를 들어 체력과 무기를 상속 계층으로 계속 표현하면:

```text
ACharacter
├─ AHealthyCharacter
├─ AArmedCharacter
├─ AHealthyArmedCharacter
├─ AHealthyStunnableCharacter
└─ AHealthyArmedStunnableCharacter
```

처럼 **기능 조합이 클래스 계층 자체를 증가시키는 문제**가 생긴다.

다중 상속을 사용한다고 해도 다음 문제가 남는다.

- 어떤 부모가 상태를 소유하는지 추적이 어려워질 수 있음
- 부모 간 책임이 섞일 수 있음
- Unreal Reflection/UCLASS 구조와 일반 C++ 다중 상속을 동일하게 취급할 수 없음
- 기능을 런타임/에디터에서 선택적으로 조합하기 어려움

따라서 Component의 장점은 "C++의 상속 제한을 우회한다"보다:

```text
기능을 독립된 상태 + 로직 단위로 만들고
필요한 Actor에 선택적으로 조합한다.
```

에 있다.

## 대표적인 책임 분리 예시

### HealthComponent

```cpp
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UDMHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    void ApplyDamage(float Damage);
    bool IsDead() const;

private:
    UPROPERTY(EditDefaultsOnly)
    float MaxHealth = 100.0f;

    float CurrentHealth = 100.0f;
};
```

두 값의 초기값은 예시다. 인스턴스가 최대 체력으로 시작해야 한다면 최종 클래스 기본값이 적용된 뒤 초기화 단계에서 `CurrentHealth = MaxHealth`로 맞춘다. 이후 최대값 변경 시 현재값을 유지·제한·비율 조정할지는 런타임 정책이다.

책임:

```text
Health 값 보유
Damage 반영
사망 조건 판단
Health 변경 알림
```

Player Character와 Enemy가 모두 Health를 가진다면 Actor 상속 계층과 무관하게 재사용할 수 있다.

### StateComponent

```cpp
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UDMStateComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    bool CanAttack() const;
    bool CanMove() const;
};
```

책임:

```text
Stun / Dead / Invincible 등 Gameplay State 보유
현재 상태에 따른 행동 가능 여부 판단
상태 변경 알림
```

### WeaponComponent

```cpp
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UDMWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    void Attack();
};
```

책임:

```text
현재 무기 상태
공격 요청
무기 교체
공격 관련 Cooldown
```

중요한 점은 Component의 이름보다 **"누가 어떤 상태를 소유하는가"가 명확해야 한다는 것**이다.

## Component 간 상호작용

기능을 Component로 나눴다고 해서 서로 아무 관계도 없어지는 것은 아니다.

예를 들어 Weapon은 공격 전에 State를 확인해야 할 수 있다.

```cpp
void UDMWeaponComponent::BeginPlay()
{
    Super::BeginPlay();

    StateComponent =
        GetOwner()->FindComponentByClass<UDMStateComponent>();
}
```

이후:

```cpp
void UDMWeaponComponent::Attack()
{
    // 이 발췌는 StateComponent가 선택 의존성인 경우다. 필수라면 누락 시에도 중단한다.
    if (StateComponent && !StateComponent->CanAttack())
    {
        return;
    }

    // 공격 처리
}
```

여기서 중요한 설계 질문은 다음이다.

### StateComponent가 반드시 필요한가?

반드시 필요한 의존성인데 매번 `FindComponentByClass` 후 `nullptr`이면 조용히 기능을 생략한다면, 잘못 구성된 Actor를 발견하기 어려울 수 있다.

```text
필수 의존성
→ 초기화 시 한 번 찾고 검증
→ 없으면 ensure/check/log 등으로 구성 오류 발견

선택적 의존성
→ nullptr 가능성을 정상 상태로 처리
```

즉 "`nullptr 체크를 하면 유연하다`"에서 끝나는 것이 아니라 **의존성이 필수인지 선택인지 먼저 결정**해야 한다.

## 책임 분리 판단 기준

### 재사용 가능성

```text
플레이어만 사용하는 기능인가?
여러 Actor에서 공통으로 사용하는 기능인가?
```

여러 종류의 Actor가 사용할 가능성이 높다면 Component 후보가 된다.

### 선택적 조합 가능성

```text
파괴 가능한 상자
└─ HealthComponent

Player
├─ HealthComponent
├─ StateComponent
└─ WeaponComponent
```

처럼 필요 여부를 Actor별로 선택할 수 있다면 Composition의 장점이 커진다.

### 상태 소유권이 독립적인가

```text
HealthComponent → Health
StateComponent  → Gameplay State
WeaponComponent → Weapon State
```

각 기능이 독립된 상태와 규칙을 가지면 분리 근거가 강해진다.

### 변경 이유가 다른가

Health 규칙 변경 때문에 Weapon 코드까지 수정해야 한다면 책임 경계가 잘못되었을 가능성이 있다.

### 분리 이후 의존성이 폭발하지 않는가

```text
A → B → C → D
```

형태의 Component 의존성이 많아지면 Composition도 복잡한 구조가 된다.

필요하다면:

- Interface
- Delegate/Event
- 상위 Coordinator
- Gameplay Tag/State Query

등을 이용해 직접 의존성을 줄이는 방향을 검토해야 한다.

## 실제 설계에서 주의할 점

Component 분리는 **파일 개수를 늘리는 리팩터링**이 아니다.

다음과 같은 경우는 오히려 분리하지 않는 편이 단순할 수 있다.

- 한 Actor에서만 사용하고 재사용 가능성이 거의 없음
- 상태가 Actor 본체와 강하게 묶여 독립적인 책임이 없음
- 분리하면 Component끼리 서로를 계속 탐색해야 함
- 데이터 흐름을 따라가기 더 어려워짐

따라서 판단은:

```text
"나중에 쓸 것 같으니 일단 Component"
```

가 아니라:

```text
책임이 독립적인가?
재사용되는가?
선택적으로 조합되는가?
분리 후 의존성이 더 명확해지는가?
```

를 기준으로 해야 한다.

Don't Melt에서 이 기준을 다시 쓴 것은 8천 줄이 넘은 GameMode를 정리할 때였다. 리스폰 수명주기는 독립된 상태와 타이머를 갖고 바뀌는 이유도 달라서 `UDMRespawnCoordinator`로 분리했다.

## 정리

- C++은 다중 상속을 지원하므로 Component를 사용하는 이유를 "C++이 단일 상속만 가능해서"라고 설명하면 안 된다.
- Unreal에서는 하나의 UObject 계열 Superclass를 중심으로 클래스 계층을 만들고, 선택적 기능은 `UActorComponent`나 Interface 등으로 조합하는 구조를 많이 사용한다.
- Composition의 핵심은 기능을 독립된 상태와 책임 단위로 분리해 필요한 Actor에 조합하는 것이다.
- Component 간 의존성은 필수/선택 여부를 먼저 결정하고, 반복 탐색보다 초기화 시 캐싱하거나 이벤트 기반 통신을 검토한다.

## 관련 개념

- [ActorComponent와 Component Architecture](../2026-08-26/ActorComponent와%20Component%20Architecture.md)
- [FindComponentByClass를 통한 Component 탐색](../2026-08-28/FindComponentByClass를%20통한%20Component%20탐색.md)
- [C++ 상속과 다형성](../../../07/TIL/2026-07-17/C++%20%EC%83%81%EC%86%8D%EA%B3%BC%20%EB%8B%A4%ED%98%95%EC%84%B1.md)
- [Scope와 접근 제어](../../../07/TIL/2026-07-13/Scope%EC%99%80%20%EC%A0%91%EA%B7%BC%20%EC%A0%9C%EC%96%B4.md)
- [Unreal Interface: 필요성부터 실전 설계까지](../2026-08-07/Unreal_Interface_%ED%95%84%EC%9A%94%EC%84%B1%EB%B6%80%ED%84%B0_%EC%8B%A4%EC%A0%84_%EC%84%A4%EA%B3%84%EA%B9%8C%EC%A7%80.md)
- HealthComponent
- StateComponent
- WeaponComponent
- TeamComponent

## 추가로 확인할 내용

- 필수 Component가 누락되었을 때 `ensure`/로그로 구성 오류를 잡는 패턴
- Component 직접 참조와 Interface/Delegate 방식의 결합도 비교
- 프로젝트의 Health/State/Weapon Component 의존 관계 다이어그램 작성
