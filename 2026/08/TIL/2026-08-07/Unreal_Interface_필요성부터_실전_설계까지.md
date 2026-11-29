# Unreal Interface: 필요성부터 실전 설계까지

## 연결되는 개념

지금까지 Interface를 세 번 다른 각도에서 스치듯 다뤘다.

```text
Circular Dependency
        → 인터페이스가 구현 클래스를 참조하면 안 된다는 의존 방향 원칙
C3668 override 오류
        → ChangeState_Implementation 오타로 인터페이스 구현이 깨진 사례
Interface 기반 Actor 탐색
        → Cast 대신 ImplementsInterface로 행동 기준 탐색
```

Interface의 필요성부터 구현 방식, 사용 상황까지 연결해서 정리했다.

## Interface가 필요한 이유

`Interface 기반 Actor 탐색`에서 확인한 문제를 다시 짚으면: 상호작용 가능한 클래스(`문`, `아이템`, `레버`)가 서로 상속 관계로 묶이지 않을 때, `Cast` 분기만으로는 클래스가 늘어날 때마다 기존 코드를 계속 수정해야 했다.

```cpp
// 클래스가 늘어날 때마다 분기가 늘어나는 구조
if (AMyDoor* Door = Cast<AMyDoor>(Target)) { Door->Open(); }
else if (APickupItem* Item = Cast<APickupItem>(Target)) { Item->PickUp(); }
else if (ALever* Lever = Cast<ALever>(Target)) { Lever->Pull(); }
// 새 상호작용 클래스가 생길 때마다 여기 계속 추가...
```

Interface는 "이 객체가 정확히 무엇인가"가 아니라 **"이 객체가 무엇을 할 수 있는가"**로 코드를 작성할 수 있게 해준다. `C++ 상속과 다형성`에서 다룬 다형성의 목적(타입별 분기 없이 확장 가능한 구조)을, 상속 관계가 전혀 없는 클래스들 사이에서도 달성하기 위한 도구다.

## C++ 순수 가상 Interface (기반 개념)

Unreal Interface를 이해하기 전에, 그 뿌리가 되는 표준 C++ 개념을 먼저 정리한다. `C++ 상속과 다형성`에서 다룬 Pure Virtual Function만으로 이루어진 클래스가 곧 C++의 "인터페이스"다.

```cpp
class IDamageable
{
public:
    virtual void TakeDamage(float Amount) = 0; // 순수 가상 함수
    virtual ~IDamageable() = default;
};

class AMyCharacter : public ACharacter, public IDamageable
{
public:
    virtual void TakeDamage(float Amount) override { /* 구현 */ }
};
```

- 이 자체는 Unreal 기능이 아니라 **표준 C++의 다중 상속을 이용한 Interface 패턴**이다. C++은 일반 클래스도 둘 이상의 Base Class를 상속할 수 있으며, 순수 가상 함수 중심의 클래스를 Interface처럼 사용하는 것은 그 활용 방식 중 하나다.
- 다만 이 순수 C++ Interface만으로는 Unreal Reflection System에 Interface 타입이 등록되지 않는다. 따라서 Blueprint에서 Unreal Interface처럼 구현 여부를 확인하거나 Blueprint 구현을 제공하려면 `UINTERFACE` 기반의 Unreal Interface 구조가 필요하다.

## Unreal UINTERFACE 구조

Unreal Interface는 특이하게 **두 개의 클래스가 쌍으로 존재**한다.

```cpp
UINTERFACE(BlueprintType, Blueprintable)
class MYGAME_API UInteractable : public UInterface
{
    GENERATED_BODY()
};

class MYGAME_API IInteractable
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    void Interact(AActor* Interactor);
};
```

- **U 클래스 (`UInteractable`)**: `UObject`를 상속받는 껍데기 클래스. `Unreal 클래스 네이밍과 타입 Prefix`에서 다룬 `U` Prefix 규칙을 따르며, 이 클래스는 **Reflection 시스템에 이 인터페이스가 존재한다는 것을 등록하는 역할**만 한다. 실제로 이 클래스에 직접 함수를 구현하지 않는다.
- **I 클래스 (`IInteractable`)**: 실제 인터페이스 함수가 선언되는 곳. `I` Prefix를 사용하며, 표준 C++의 순수 가상 인터페이스처럼 구현 클래스가 실제로 상속받는 대상이다.

```text
왜 두 개로 나뉘어 있는가
        │
U클래스(UInterface 파생)
        → Unreal Reflection System이 인식할 Interface 타입 정보 제공
        │
I클래스(일반 C++ 클래스)
        → 실제 Interface 함수 선언과 C++ 구현 계약 담당
        │
        ▼
구현 클래스
        → UObject 계열 Superclass + I클래스를 함께 상속
```

중요한 점은 이 구조가 **"C++이 일반 클래스의 다중 상속을 지원하지 않기 때문"이 아니라는 것**이다. C++ 자체는 다중 상속을 지원한다. Unreal Interface가 U클래스와 I클래스로 나뉘는 핵심 이유는 **Reflection에 노출되는 Interface 타입 정보와 실제 C++ Interface 계약을 분리해서 다루기 위해서**다.

또한 `BlueprintType`과 `Blueprintable`은 역할이 다르다.

- `BlueprintType`: Blueprint에서 이 타입을 변수 등의 타입으로 사용할 수 있게 한다.
- `Blueprintable`: Blueprint 클래스가 이 Interface를 직접 구현할 수 있게 한다.

따라서 이 글처럼 Blueprint 구현까지 전제로 한다면 `UINTERFACE(BlueprintType, Blueprintable)`처럼 의도를 명시하는 편이 명확하다.

## Interface 구현과 implements 개념

특정 Actor가 이 Interface를 "구현한다"는 것은, 그 클래스가 `I` 클래스를 상속받고 필요한 함수를 정의하는 것을 의미한다.

```cpp
UCLASS()
class AMyDoor : public AActor, public IInteractable
{
    GENERATED_BODY()
public:
    virtual void Interact_Implementation(AActor* Interactor) override;
};
```

- `AMyDoor`는 `AActor`라는 UObject 계열 Superclass와 `IInteractable`이라는 C++ Interface를 함께 상속한다. C++ 문법 관점에서는 다중 상속이며, Unreal의 일반적인 UCLASS 설계에서는 하나의 UObject 계열 Superclass를 두고 필요한 Interface의 I클래스를 추가 Base로 사용하는 형태가 흔하다.
- 다른 코드는 구체 타입이 `AMyDoor`인지에 의존하지 않고, 해당 객체가 `IInteractable`을 구현하는지만 확인해서 상호작용할 수 있다 (`Interface 기반 Actor 탐색`의 `ImplementsInterface` 참고).

## BlueprintNativeEvent Interface: _Implementation()과 Execute_Function()

인터페이스 함수를 C++과 Blueprint 양쪽에서 구현 가능하게 하려면 `UFUNCTION과 함수 Reflection`에서 다룬 `BlueprintNativeEvent`를 사용한다.

```cpp
// I 클래스 선언
UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
void Interact(AActor* Interactor);
```

```cpp
// 구현 클래스의 .cpp
void AMyDoor::Interact_Implementation(AActor* Interactor)
{
    // 실제 구현
}
```

- `_Implementation` 접미사가 붙은 함수를 정의하는 규칙은 `UFUNCTION과 함수 Reflection`, 그리고 실제로 이 오타 때문에 발생했던 `C3668 override 오류`에서 다룬 내용과 연결된다.
- `BlueprintNativeEvent` 또는 `BlueprintImplementableEvent`로 선언된 **Blueprintable Interface 함수를 C++에서 호출하면서 C++ 구현과 Blueprint Override를 모두 정상적으로 Dispatch하려면 UHT가 생성한 `Execute_함수이름` Wrapper를 사용한다.**

```cpp
if (IsValid(TargetActor) &&
    TargetActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
{
    IInteractable::Execute_Interact(TargetActor, this);
}
```

`Execute_Interact`는 대상 객체의 Unreal Interface 구현을 통해 호출을 전달하므로, C++ 구현뿐 아니라 Blueprint Override도 포함해서 올바른 구현을 선택할 수 있다.

반면 `_Implementation()`을 직접 호출하는 것은 의미가 다르다.

```cpp
// 특정 C++ 구현만 의도적으로 직접 호출하는 경우
MyDoor->Interact_Implementation(this);
```

이 방식은 **Blueprint Override를 거치지 않고 C++ 구현만 직접 호출**한다. 따라서 일반적인 Interface 호출 경로로 사용하기보다는, 정말 C++ 구현만 호출해야 하는 특수한 경우에 의미가 있다.

또한 `TargetActor`를 `AActor*`로 들고 있다면 `TargetActor->Interact()`처럼 직접 호출할 수 없다. `AActor` 자체에는 `Interact()`가 선언되어 있지 않기 때문이다. 이런 Generic UObject/Actor Reference에서 Interface 함수를 호출하고 Blueprint 구현까지 지원하려면 `Execute_Interact`가 적절한 경로다.

## 순수 가상 함수 vs BlueprintNativeEvent

두 방식 모두 "인터페이스 함수를 선언하고 파생 클래스가 구현한다"는 목적은 같지만, 강제성과 사용 범위가 다르다.

| 구분 | 순수 가상 함수 (`= 0`) | BlueprintNativeEvent |
|---|---|---|
| 구현 강제 여부 | 구체 파생 클래스에서 최종 재정의가 필요 | 구현하지 않으면 빈 기본 동작(또는 별도 지정 가능) |
| Blueprint 구현 가능 여부 | 불가능 | 가능 |
| 호출 방식 | 일반 가상 함수처럼 C++에서 직접 호출 가능 | C++/Blueprint Override를 모두 포함하려면 `Execute_` Wrapper 사용 |
| 기본 구현 제공 | 별도의 클래스 외부 정의는 가능하며 순수 가상 상태는 유지 | C++에서 기본 `_Implementation` 제공 가능 |

- 순수 가상 함수는 **"구체 C++ 인스턴스를 만들기 전에 구현을 요구하는" 강한 계약**이 필요할 때 적합하다.
- `BlueprintNativeEvent`는 **"Blueprint에서도 구현 가능해야 하고, 기본 동작이 있어도 되는" 유연한 계약**이 필요할 때 적합하다.

## Interface와 상속의 차이

`상속과 다형성`에서 다룬 일반 상속(`class Derived : public Base`)과 Interface는 비슷해 보이지만 근본적으로 다른 질문에 답한다.

```text
상속 (is-a 관계)
"이 클래스는 저 클래스의 한 종류인가?"
AMyCharacter는 ACharacter의 한 종류다.

Interface (can-do 관계)
"이 클래스는 이 행동을 할 수 있는가?"
AMyDoor도, APickupItem도, ALever도 "상호작용 가능하다"는 행동을 공유한다.
```

- C++ 자체는 다중 상속을 지원하므로, **상속과 Interface의 차이를 '부모를 하나만 가질 수 있는가'로 설명하면 정확하지 않다.** 더 중요한 차이는 설계 의도다.
- 일반 상속은 주로 **is-a 관계와 공통 상태/구현의 재사용**을 표현하고, Interface는 서로 다른 클래스가 **공통 행동 계약(can-do)**을 공유하도록 만드는 데 사용한다.
- 하나의 클래스가 여러 Interface를 동시에 구현할 수 있으므로, 서로 다른 기능 계약을 상속 계층과 분리해 조합하기 좋다.
- 판단 기준: "이 객체가 저 객체의 한 종류이며 상태·구현까지 공유해야 하는가?"라면 일반 상속을 우선 검토하고, "서로 다른 객체들이 같은 행동 계약만 공유하면 되는가?"라면 Interface를 우선 검토한다.

## Blueprint Interface → C++ Interface 전환

Unreal은 Blueprint 에디터만으로도 인터페이스(Blueprint Interface 애셋)를 만들 수 있다. 프로젝트가 커지면서 이를 C++로 옮겨야 하는 경우가 흔한데, 이때 고려할 지점은 다음과 같다.

- Blueprint Interface의 함수 이름과 매개변수를 C++ `UINTERFACE`/`I클래스`로 정확히 동일하게 재현해야 하며, 이름이 다르면 기존에 Blueprint 그래프에서 연결해둔 내용이 깨질 수 있다.
- `C++ 클래스와 Blueprint 상속 구조`에서 다룬 Reparent와 유사하게, 인터페이스를 교체하는 작업도 기존에 이 인터페이스를 구현하고 있던 모든 Blueprint/C++ 클래스에 영향을 준다.
- 이 전환 작업의 구체적인 절차(에디터에서 Blueprint Interface를 C++로 마이그레이션하는 정확한 방법)는 아직 실제로 수행해본 적이 없어 세부 단계까지는 확인하지 못했다.

## Interface 기반 Save/Load Actor 설계

아래 코드는 Interface를 찾고 상태 이벤트를 전달하는 발췌다. 저장 데이터를 직렬화하고 Persistent ID에 매핑해 슬롯에 기록한 뒤 복원하는 과정은 별도다.

`UPROPERTY와 Property System`에서 다룬 `SaveGame` 지정자와 Interface를 결합하면, "저장 가능한 모든 종류의 Actor"를 상속 관계와 무관하게 다룰 수 있는 설계가 가능하다.

```cpp
UINTERFACE(BlueprintType, Blueprintable)
class USavableState : public UInterface
{
    GENERATED_BODY()
};

class ISavableState
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
    void ChangeState(bool bIsSaved);
};
```

```cpp
// 저장 시스템 쪽 코드
TArray<AActor*> SavableActors;
UGameplayStatics::GetAllActorsWithInterface(GetWorld(), USavableState::StaticClass(), SavableActors);

for (AActor* Actor : SavableActors)
{
    ISavableState::Execute_ChangeState(Actor, true);
}
```

- 이 구조는 `Circular Dependency`에서 실제로 겪었던 `MySavableState`/`MyPickUp` 사례와 정확히 대응된다. 그 사례에서 인터페이스(`MySavableState`)는 구현 클래스(`MyPickUp`)의 존재를 몰라야 했고, 이 원칙을 지켰기 때문에 `AMyPickUp` 외에 앞으로 추가될 다른 저장 가능한 클래스들(상자, 문, NPC 등)도 이 인터페이스만 구현하면 자동으로 저장 시스템에 포함될 수 있다.
- `GetAllActorsWithInterface`로 저장 대상을 찾는 방식은 `GetAllActorsOfClass`보다 유연하다: 저장이 필요한 Actor들이 서로 상속 관계로 묶여 있지 않아도(캐릭터, 아이템, 환경 오브젝트가 모두 다른 계층에 있어도) 하나의 기준으로 묶을 수 있기 때문이다.
- `C3668 override 오류`에서 실제로 겪었던 것처럼, `ChangeState_Implementation`의 이름을 정확히 맞추는 것이 이 전체 시스템이 정상 동작하기 위한 전제 조건이라는 것도 실제 경험으로 재확인된 부분이다.

## 정리

- Interface는 "이 객체가 무엇인가"가 아니라 "무엇을 할 수 있는가"로 서로 무관한 클래스들을 하나의 기준으로 묶는 도구다.
- Unreal Interface는 U클래스(Reflection에서 Interface 타입을 인식하기 위한 `UInterface` 파생 클래스)와 I클래스(실제 C++ Interface 함수 선언 및 구현 계약)가 쌍으로 존재한다. 이 구조를 C++의 다중 상속 제한 때문이라고 이해하면 안 된다. C++은 일반 클래스의 다중 상속을 지원한다.
- Blueprint에서 직접 구현 가능한 C++ Interface를 만들려면 `Blueprintable`을 명시하는 것이 명확하며, `BlueprintType`은 Blueprint에서 타입으로 사용할 수 있게 하는 별도의 지정자다.
- `BlueprintNativeEvent`의 C++ 구현은 `_Implementation`으로 제공한다. C++ 구현과 Blueprint Override를 모두 포함한 일반적인 Unreal Interface Dispatch가 필요할 때는 `Execute_함수이름` Wrapper를 사용한다. `_Implementation` 직접 호출은 Blueprint Override를 우회하고 C++ 구현만 호출한다.

## 관련 개념

- [C++ 상속과 다형성 (Pure Virtual Function, Abstract Class)](../../../07/TIL/2026-07-17/C++%20%EC%83%81%EC%86%8D%EA%B3%BC%20%EB%8B%A4%ED%98%95%EC%84%B1.md)
- Reflection System / UHT
- [UFUNCTION과 함수 Reflection (BlueprintNativeEvent, _Implementation)](../../../07/TIL/2026-07-28/UFUNCTION%EA%B3%BC%20%ED%95%A8%EC%88%98%20Reflection.md)
- Circular Dependency (인터페이스-구현체 의존 방향)
- C3668 override 오류 (_Implementation 오타 실제 사례)
- [Interface 기반 Actor 탐색 (ImplementsInterface, GetAllActorsWithInterface)](../2026-08-05/Interface%20기반%20Actor%20탐색.md)
- UPROPERTY의 SaveGame 지정자
- TSubclassOf / StaticClass (인터페이스 클래스 정보 조회)

## 추가로 확인할 내용

- Blueprint Interface를 C++ UINTERFACE로 마이그레이션하는 정확한 절차
- Execute_ 함수의 내부 동작(어떻게 C++/Blueprint 구현 중 올바른 것을 찾아 호출하는지)을 더 구체적으로 확인
- Interface 기반 Save/Load 설계를 실제 SaveGame 시스템과 통합해서 구현해보기

## 참고 자료

- Epic Games — [Interfaces in Unreal Engine](https://dev.epicgames.com/documentation/unreal-engine/interfaces-in-unreal-engine)
- Epic Games — [Implementing Blueprint Interfaces in Unreal Engine](https://dev.epicgames.com/documentation/unreal-engine/implementing-blueprint-interfaces-in-unreal-engine)
- cppreference — [Derived classes](https://en.cppreference.com/w/cpp/language/derived_class)
