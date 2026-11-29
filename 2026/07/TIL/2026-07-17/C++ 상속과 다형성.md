# C++ 상속과 다형성

## 궁금했던 점

Base Pointer로 호출해도 실제로는 Derived의 동작이 선택되는 이유, 그리고 "중복 코드가 있으니 무조건 Base Class로 묶는다"는 접근이 왜 항상 옳지 않은지 정리했다.

## 개념과 동작 방식

상속은 Is-A 관계를 표현한다("Warrior is a Character"). 문제는 같은 이름의 함수를 각 클래스에 만드는 것만으로는 Runtime Polymorphism이 성립하지 않는다는 점이다.

```cpp
class Character { public: void Attack() { /*...*/ } };
class Warrior : public Character { public: void Attack() { /*...*/ } };

Warrior W;
Character* Ptr = &W;
Ptr->Attack(); // virtual이 아니면 Character::Attack 호출 (Static Type 기준)
```

Base 함수를 `virtual`로 선언하면, 실제 객체(Dynamic Type)에 맞는 Override가 Runtime에 선택된다(Dynamic Dispatch).

```cpp
class Character { public: virtual void Attack() { /*...*/ } };
class Warrior : public Character { public: void Attack() override { /*...*/ } };

Ptr->Attack(); // 이제 Warrior::Attack() 선택
```

일반적인 구현은 vtable/vptr을 사용하지만, C++ 표준이 vtable이라는 특정 구현을 요구하는 것은 아니다. 정확한 표현은 "virtual 호출은 Dynamic Dispatch를 사용하며, 일반적인 구현에서 vtable이 쓰인다"이다.

## 코드 예시

```cpp
// override는 Base virtual과 Signature가 일치하는지 컴파일러가 검증하게 한다
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

// Pure Virtual Function -> Abstract Class, 인스턴스화 불가
class Character { public: virtual void Attack() = 0; };

// Base Pointer로 delete할 가능성이 있다면 virtual Destructor 필요
class Character { public: virtual ~Character() = default; };
```

일반 C++ Abstract Class와 Unreal Interface는 겉모습이 비슷해도 서로 다른 것을 해결한다.

```cpp
// 일반 C++: Pure Virtual Function만 있는 Abstract Class
class ISavable
{
public:
    virtual void Save() = 0;
};
```

```cpp
// Unreal: U클래스(Reflection 등록) + I클래스(실제 함수) 이중 구조
UINTERFACE(BlueprintType, Blueprintable)
class USavable : public UInterface { GENERATED_BODY() };

class ISavable
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    void Save();
};
```

`BlueprintType`은 타입 노출, `Blueprintable`은 Blueprint 구현 허용, `BlueprintCallable`은 함수 호출 노출을 맡는다. Blueprint 구현을 포함해 C++에서 호출할 때는 `ISavable::Execute_Save`를 쓴다. 일반 C++ Interface에는 이 Reflection 등록 과정이 없다.

## 언제 사용하는가

### 상속을 쓰는 경우
"이 객체는 이 Base의 한 종류인가?"에 답이 Yes일 때. Unreal의 `UObject → AActor → APawn → ACharacter`가 대표적이다.

### virtual Function을 쓰는 경우
Base API로 호출하지만 Derived별 동작을 Runtime에 선택해야 할 때.

### Interface를 쓰는 경우
서로 다른 상속 계층의 객체가 같은 Capability를 가져야 할 때. 단, "Pure Virtual Function만 가진 C++ Class"와 Unreal의 `UINTERFACE`/`IInterface`는 Reflection·Blueprint 지원 구조가 다르므로 같은 것으로 보면 안 된다.

### Component(Composition)를 쓰는 경우
Health, Inventory, Weapon처럼 선택적 기능을 Actor마다 조합해야 할 때. 이런 기능까지 Character 상속 계층으로 표현하면 클래스 조합이 복잡해진다.

```text
상속      → Is-A / 공통 virtual Interface
Component → Has-A / 선택 가능한 기능 조합
Interface → 서로 다른 타입이 공유하는 Capability Contract
```

## Unreal Gameplay Framework와의 연결

```text
UObject → AActor → APawn → ACharacter
```

이 상속 계층은 `ACharacter is an APawn`, `APawn is an AActor`라는 종류 관계를 표현한다. 반면 `ADMPlayerCharacter`가 필요로 하는 `HealthComponent`, `StateComponent`, `WeaponComponent`는 이 상속 계층에 넣지 않고 Composition으로 조합하며, `AMyPickup`처럼 서로 무관한 클래스가 공유해야 하는 행동은 `ISavable` 같은 Interface로 표현한다.

## 헷갈리기 쉬운 부분

- `override` Signature를 잘못 작성해서(`void Attak() override;`) Base에 대응 virtual이 없다는 컴파일 에러가 나는 경우 — Unreal의 `C3668`이 이 종류의 오류다.
- Polymorphic Base를 `delete`할 가능성이 있는데 virtual Destructor를 빠뜨리는 경우 — 단, 이는 일반 C++ `new/delete` 객체에 해당하는 이야기이며, Unreal `UObject`/`AActor`는 GC 기반이라 이 소유권 모델을 그대로 적용하면 안 된다.
- "코드 중복이 있으니 무조건 Base Class로 합친다"는 판단 — 관계가 Is-A가 아니라면 Interface나 Component가 더 적합할 수 있다.

## 정리

Runtime Polymorphism의 핵심은 같은 이름의 함수가 아니라 virtual Function을 통한 Dynamic Dispatch이며, Unreal에서는 관계의 성격(Is-A/Capability/Has-A)에 따라 상속·Interface·Component를 구분해서 선택해야 한다.

## 관련 문서

- [Scope와 접근 제어](../2026-07-13/Scope와%20접근%20제어.md)

## 참고 자료

- https://en.cppreference.com/w/cpp/language/virtual
