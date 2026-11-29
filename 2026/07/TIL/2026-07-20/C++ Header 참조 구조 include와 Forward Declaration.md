# C++ Header 참조 구조: #include와 Forward Declaration

## 궁금했던 점

Unreal에서 UObject Pointer Member를 선언할 때마다 Header를 Include해야 하는지, Forward Declaration으로 충분한지 판단 기준이 필요해서, "이름만 알면 되는가" vs "Complete Definition이 필요한가"를 기준으로 정리했다.

## 개념과 동작 방식

`#include`는 전처리 단계에서 Header 내용을 현재 Translation Unit에 포함시키는 지시문이다. Header Dependency가 늘어날수록 그 Header 변경이 더 많은 Translation Unit의 재컴파일로 이어질 수 있다. 따라서 "무조건 include를 줄인다"가 아니라 "이 Header가 이 타입의 Complete Definition을 정말 필요로 하는가"를 판단한다.

```cpp
class AWeapon; // Forward Declaration: "이런 이름의 타입이 존재한다"만 알림, Incomplete Type
```

Incomplete Type으로 할 수 있는 일은 제한적이다. Pointer/Reference Member는 대상의 크기를 몰라도 선언 가능하지만, 값 Member와 상속은 Compiler가 크기/Layout을 계산해야 하므로 Complete Type이 필요하다.

```cpp
// 일반 C++: Pointer/Reference는 Forward Declaration으로 충분
class WeaponStats;
class Inventory
{
    WeaponStats* Stats;       // OK
    WeaponStats& GetStats();  // OK
};

// 값 Member는 Complete Type 필요 (sizeof 계산 때문)
#include "WeaponStats.h"
class Inventory { WeaponStats Stats; };
```

Unreal `UObject`/`AActor`는 이 "값 Member Complete Type" 예시에 해당하지 않는다. UObject/Actor는 일반 C++ Value Object처럼 멤버에 직접 Embed하는 객체 모델이 아니며, 참조는 보통 Pointer(`TObjectPtr`) 기반으로 표현한다.

## 코드 예시

아래는 Unreal 모듈 안의 헤더와 소스 발췌다. `AWeapon`의 참조 멤버를 선언할 때는 전방 선언으로 충분하고, `Fire()`를 호출하는 소스에서는 해당 멤버가 선언된 `Weapon.h`가 필요하다.

```cpp
// MyCharacter.h — AWeapon 선언에는 전방 선언으로 충분
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyCharacter.generated.h"

class AWeapon;

UCLASS()
class AMyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    void FireWeapon();

private:
    UPROPERTY()
    TObjectPtr<AWeapon> CurrentWeapon;
};
```

```cpp
// MyCharacter.cpp — 실제 API를 호출하는 지점에서 Include
#include "MyCharacter.h"
#include "Weapon.h"

void AMyCharacter::FireWeapon()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->Fire();
    }
}
```

상속에는 Base Class의 Complete Type이 항상 필요하다.

```cpp
#include "BaseCharacter.h"
class AMyCharacter : public ABaseCharacter { };
```

## 언제 사용하는가

### Forward Declaration으로 충분한 경우
`Type*`, `Type&` Member 선언, 함수 Signature에서 타입 이름만 필요한 경우. 실제 Member Function을 호출하는 지점에서는 타입 정의가 보여야 한다. 보통 호출을 구현하는 `.cpp`에서 해당 헤더를 직접 포함한다.

### 완전 타입이 필요한 경우
값 Member(`Type Value;`), 상속(Base Class), 그리고 Member Access(`Ptr->Function()`)를 실제로 호출하는 지점. `Ptr->Fire()`를 컴파일하려면 Compiler가 `AWeapon`에 `Fire()`가 있는지, Signature와 접근 권한이 무엇인지 알아야 하므로 Complete Definition이 필요하다.

완전 타입의 정의는 사용 지점에서 보이면 된다. 직접 include는 필요한 정의를 간접 include에 의존하지 않고 가져오는 소스 구성 관례다.

### Circular Include를 완화하는 경우
서로 Pointer 관계만 필요하다면 양쪽에서 Forward Declaration을 사용해 순환 참조를 약하게 만들 수 있다. 단, 두 클래스가 서로의 구현 세부까지 Header에서 필요로 한다면 "Forward Declaration으로 Compile만 통과시키는" 임시방편보다 책임 경계 자체를 재검토해야 한다.

## 판단표

| 사용 형태 | Forward Declaration만으로 충분? |
|---|---|
| `Type*`, `Type&` | O (멤버 접근 시점에는 완전한 정의 필요) |
| 일반 C++ 값 Member(`Type Value;`) | X, 선언 지점에서 완전한 정의 필요 |
| Base Class(상속) | X, 선언 지점에서 완전한 정의 필요 |
| `TObjectPtr<AUObjectType>` | 보통 O, `.cpp`에서 실제 API 사용 시 Include |
| `Ptr->Function()` 호출부 | X, 호출 지점에서 완전한 정의 필요 |

## 헷갈리기 쉬운 부분

- `AWeapon Weapon;`처럼 UObject/Actor를 값 Member Complete Type 예제로 다루는 것 — UObject는 그런 방식으로 쓰지 않는다.
- `TObjectPtr<T>`처럼 Template 안에 Pointer가 있어 보이면 무조건 Forward Declaration이 가능하다고 일반화하는 것 — Template의 Complete Type 요구사항은 구현에 따라 다르므로 실제 API 문서를 확인해야 한다.
- `#pragma once`가 순환 참조 문제 자체를 해결해준다고 착각하는 것 — 재포함만 막을 뿐, 서로의 Complete Definition이 필요한 시점 문제는 별개다.
- Public Header에서 다른 Module 타입의 Complete Definition이 실제로 필요한데 Forward Declaration만으로 우회하려는 것 — 이 경우 그 Module은 `PublicDependencyModuleNames` 후보로 다뤄야 한다.

## 정리

Forward Declaration은 타입의 이름만 알려줄 뿐 Complete Definition을 제공하지 않으며, 값 멤버 선언, 상속, 멤버 접근 지점에서는 타입의 완전한 정의가 보여야 한다. 직접 `#include`는 그 정의를 가져오고 의존성을 명확히 하는 일반적인 방법이다. UObject Pointer Property는 Header에서 Forward Declaration, `.cpp`의 실제 API 호출 지점에서 Include하는 패턴이 Unreal에서 자연스럽다.

## 관련 문서

- [Pointer와 Reference](../2026-07-13/Pointer와%20Reference.md)
- [Unreal API 매크로: 모듈 간 Export / Import](Unreal%20API%20매크로%20모듈%20간%20Export%20Import.md)

## 참고 자료

- https://en.cppreference.com/w/cpp/language/class#Forward_declaration
