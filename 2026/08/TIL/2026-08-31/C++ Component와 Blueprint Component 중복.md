# C++ Component와 Blueprint Component 중복

## 연결되는 개념

`C++ 클래스와 Blueprint 상속 구조`에서 Blueprint Child가 Native Parent의 기능을 상속받는 구조를 정리했고, `CreateDefaultSubobject와 Native Component`에서 C++ Constructor에 기본 Component를 만드는 방법을 다뤘다.

실제 Blueprint를 C++ 클래스로 옮기는 과정에서 **Blueprint에 이미 존재하던 Component와 C++에서 새로 만든 Native Component가 동시에 남는 문제**가 발생할 수 있다.

```text
기존 Blueprint
BP Actor
└─ Box Component

C++ 전환 후
Native Parent Constructor
└─ Box = CreateDefaultSubobject<UBoxComponent>(...)

        +

기존 BP Child
└─ 기존 Box Component

        ↓
같은 역할의 Component가 2개 존재
```

Component 중복은 이름만의 문제가 아니다. C++과 Blueprint에서 같은 역할의 Component를 각각 생성하는 경우를 살펴봤다.

## 개념과 원리

C++의 Native Default Component와 Blueprint에서 추가한 Component는 같은 Component 하나를 자동으로 공유하는 것이 아니다.

```cpp
AMyPickUp::AMyPickUp()
{
    Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    SetRootComponent(Box);
}
```

이 코드를 추가했다고 해서 Blueprint Child에 이미 존재하던 Box Component가 자동으로 Native Component로 변환되거나, 기존 Blueprint 설정이 자동 이전된다고 가정하면 안 된다.

Blueprint Child는 Parent에서 상속받은 Native Component를 가지면서, Blueprint 자체에서 별도의 Component를 추가할 수도 있다.

따라서 실제 인스턴스에는 다음 두 Component가 동시에 존재할 수 있다.

```text
BP_MyPickUp
├─ Box            ← C++ Parent에서 상속받은 Native Component
└─ BoxCollision   ← Blueprint에서 기존에 직접 추가한 Component
```

문제의 핵심은 **이름 충돌이 아니라 역할 중복**이다.

> 참고: [Epic Games - Blueprint Class Assets](https://dev.epicgames.com/documentation/unreal-engine/blueprint-class-assets-in-unreal-engine)

## 실제로 확인해야 하는 중복 패턴

### 패턴 1: 같은 역할을 C++와 Blueprint 양쪽에서 생성

예를 들어 기존 Blueprint에서 Collision Box를 이미 만들었다.

```text
BP_MyPickUp
└─ Box Collision
```

이후 C++ Parent에 다음 코드를 추가한다.

```cpp
Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
SetRootComponent(Box);
```

Blueprint Child를 다시 열어 Components Tree를 확인했을 때 **상속받은 Native Box와 Blueprint에서 만들었던 Box가 함께 존재한다면**, 변환이 아니라 중복 생성이 일어난 것이다.

이 상태에서는 다음 문제가 발생할 수 있다.

- 두 Collision Component가 모두 Overlap을 발생시킴
- 어느 Component에 Collision Profile이 적용된 것인지 혼동
- Root/Attachment 구조가 예상과 달라짐
- Blueprint 그래프가 기존 BP Component를 계속 참조함
- C++에서는 Native Component를 수정하지만 실제 이벤트는 다른 BP Component에서 발생

즉 컴파일 에러보다 **실행 결과가 이상해지는 형태**로 나타날 가능성이 크다.

### 패턴 2: Native Component와 Blueprint 변수 노출을 혼동

Native Component가 Blueprint 그래프에서 보이지 않는 문제와 Component 중복 문제는 별개의 문제다.

```cpp
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
TObjectPtr<UBoxComponent> Box;
```

이 선언에서:

- `UPROPERTY` Specifier는 Property의 Reflection/Editor/Blueprint 노출 정책을 결정한다.
- `CreateDefaultSubobject`는 Native Component를 실제로 구성한다.

따라서 Blueprint에서 접근이 어렵다고 해서 **새 Component를 하나 더 추가하는 방식으로 해결하면 안 된다.**

## 왜 이런 문제가 발생했는가

Blueprint 기능을 C++로 옮길 때 흔히 다음 순서로 작업한다.

```text
기존 BP에서 기능 구현
        ↓
동일 기능을 C++ Parent에 다시 구현
        ↓
BP Child의 Parent Class 변경
```

여기서 **Graph 로직만 C++로 옮기고 Blueprint의 기존 Component 구조를 그대로 남겨두면** 동일 책임이 양쪽에 동시에 존재할 수 있다.

즉 문제는:

```text
"Native Component가 Blueprint Component를 덮어쓰지 않았다"
```

가 아니라:

```text
"기존 Blueprint 구조를 정리하지 않은 상태에서
동일한 책임을 Native Parent에도 추가했다"
```

이다.

이 관점으로 보면 해결도 "이름을 맞춘다"가 아니라 **어느 계층이 Component의 소유권과 기본 구성을 담당할 것인지 결정하는 문제**가 된다.

## 해결 및 검증 방법

### Components Tree에서 출처를 확인한다

먼저 Blueprint Child를 열어:

```text
상속받은 Native Component
Blueprint에서 직접 추가한 Component
```

를 구분한다.

같은 역할의 두 Component가 존재하는지부터 확인해야 한다.

### C++를 기준 구조로 삼을지 결정한다

모든 파생 Blueprint가 공통으로 가져야 하는 Component라면:

```text
C++ Parent
└─ Native Component

BP Child
└─ Native Component의 기본값/Asset만 조정
```

처럼 한 곳을 Source of Truth로 두는 편이 명확하다.

### 기존 Blueprint Component를 제거하기 전 참조를 확인한다

기존 BP Component를 바로 삭제하기 전에 다음을 확인한다.

- Blueprint Graph에서 해당 Component 변수를 참조하는 노드
- Collision 설정
- Mesh/Material/Asset 설정
- Relative Transform
- Event Binding
- Child Component

Native Component를 만든다고 해서 기존 Blueprint Component의 설정이 **자동으로 안전하게 이전된다고 가정하지 않는다.**

### 중복을 제거한 뒤 동작을 다시 확인한다

검증 항목:

```text
[ ] Components Tree에 동일 역할 Component가 하나만 남았는가?
[ ] RootComponent가 의도한 Component인가?
[ ] Collision Profile이 동일한가?
[ ] Overlap 이벤트가 한 번만 발생하는가?
[ ] BP Graph가 삭제한 Component를 참조하지 않는가?
[ ] Mesh / Transform / Asset 설정이 유지되었는가?
```

## 판단 기준: 어느 쪽에서 Component를 추가해야 하는가

### C++에서 생성하는 편이 적합한 경우

- 모든 파생 클래스가 반드시 가져야 하는 핵심 Component
- Gameplay 로직이 Native Component의 존재를 전제로 하는 경우
- Network/Collision/State 등 구조적으로 필수인 Component

```text
예:
HealthComponent
StateComponent
Collision Root
Weapon Logic Component
```

### Blueprint에서 추가하기 적합한 경우

- 특정 Blueprint Variant만 필요한 시각적/연출용 Component
- Designer가 클래스별로 선택적으로 추가해야 하는 구성
- C++ Gameplay 구조의 필수 전제가 아닌 Component

핵심은 "`C++가 좋고 Blueprint가 나쁘다`"가 아니라:

```text
이 Component의 책임과 소유 위치를 한 곳으로 정한다.
```

이다.

## 정리

- Native Component를 새로 만들었다고 기존 Blueprint Component가 자동으로 대체되거나 설정이 자동 이전된다고 가정하면 안 된다.
- Blueprint Child는 Native Component를 상속받으면서 Blueprint 자체 Component를 추가로 가질 수 있으므로 동일 책임의 Component가 중복될 수 있다.
- 중복 문제는 이름보다 **생성 책임이 C++와 Blueprint 양쪽에 남아 있는 것**이 핵심 원인이다.
- 해결할 때는 Components Tree, Blueprint 참조, Collision/Transform/Asset 설정을 확인한 뒤 하나의 구조만 남긴다.

## 관련 개념

- [CreateDefaultSubobject와 Native Component](../2026-08-28/CreateDefaultSubobject와%20Native%20Component.md)
- [C++ 클래스와 Blueprint 상속 구조](../../../07/TIL/2026-07-22/C++%20%ED%81%B4%EB%9E%98%EC%8A%A4%EC%99%80%20Blueprint%20%EC%83%81%EC%86%8D%20%EA%B5%AC%EC%A1%B0.md)
- [C++와 Blueprint의 역할 분리](../../../07/TIL/2026-07-22/C++%EC%99%80%20Blueprint%EC%9D%98%20%EC%97%AD%ED%95%A0%20%EB%B6%84%EB%A6%AC.md)
- [UPROPERTY와 Property System](../../../07/TIL/2026-07-27/UPROPERTY%EC%99%80%20Property%20System.md)
- [CDO와 Class Defaults](../../../07/TIL/2026-07-28/CDO%EC%99%80%20Class%20Defaults.md)
- Component Ownership
- RootComponent

## 추가로 확인할 내용

- 기존 Blueprint Component 제거 전/후 Collision·Transform·Asset 설정 비교
- 동일 Overlap 이벤트가 중복 호출되는지 로그로 확인
- Blueprint Reparenting 이후 상속 Component 표시 방식 확인
