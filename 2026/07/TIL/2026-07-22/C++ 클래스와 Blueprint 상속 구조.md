# C++ 클래스와 Blueprint 상속 구조

## 연결되는 개념

`C++와 Blueprint의 역할 분리`를 이해하려면 먼저 두 쪽이 서로 별개의 시스템이 아니라 **하나의 Unreal Class 계층 안에서 연결될 수 있다**는 점을 이해해야 한다.

대표적인 구조:

```text
ACharacter
    ↓
ADMPlayerCharacter      (C++ Native Class)
    ↓
BP_DMPlayerCharacter    (Blueprint Generated Class)
```

여기서 중요한 질문은:

```text
"C++가 빠르고 Blueprint가 느리다"
```

가 아니라:

```text
어떤 API와 구조를 Native Parent가 소유하고,
어떤 Default/Asset/Content Variation을 Blueprint Child가 담당할 것인가?
```

이다.

> 참고  
> Epic Games - Introduction to Blueprints  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/introduction-to-blueprints-visual-scripting-in-unreal-engine  
>
> Epic Games - Exposing C++ to Blueprints  
> https://dev.epicgames.com/documentation/unreal-engine/exposing-cplusplus-to-blueprints-visual-scripting-in-unreal-engine

## Native Parent와 Blueprint Child

Unreal에서는 C++ `UCLASS`를 부모로 하는 Blueprint Class를 만들 수 있다.

```cpp
UCLASS(Blueprintable)
class DONTMELT_API ADMPlayerCharacter
    : public ACharacter
{
    GENERATED_BODY()
};
```

그 위에:

```text
BP_DMPlayerCharacter
```

를 만들면 Blueprint Generated Class가 `ADMPlayerCharacter`를 상속한다.

개념적으로:

```text
Native C++ Class
→ 공통 Type / API / 기본 동작

Blueprint Child
→ 해당 Type을 기반으로 만든 Content Variant
```

이다.

Blueprint도 Unreal의 `UClass` 체계에 참여하며, Blueprint Class는 Native Parent가 제공하는 Reflection-visible Property/Function을 사용할 수 있다.

## "상속받는다"와 "Blueprint에서 보인다"는 다른 문제다

C++ 상속 관계가 존재한다고 해서 모든 C++ Member가 Blueprint Graph에 자동 노출되는 것은 아니다.

예:

```cpp
private:
    float InternalValue;
```

이 Member는 C++ Object 구조의 일부지만 Blueprint에서 직접 사용할 수 없다.

반면:

```cpp
UPROPERTY(
    EditDefaultsOnly,
    BlueprintReadOnly
)
float MaxHealth = 100.0f;
```

는 Reflection Metadata를 통해 Editor/Blueprint에 노출될 수 있다.

함수도 마찬가지다.

```cpp
UFUNCTION(BlueprintCallable)
void StartSprint();
```

따라서 두 질문을 분리한다.

```text
C++ Inheritance
→ 이 Class가 Parent Type의 구조/동작을 상속하는가?

Reflection Exposure
→ Blueprint Editor에서 이 Member를 읽거나 호출할 수 있는가?
```

## Native Parent가 소유할 것: Core Logic과 API Boundary

C++ Parent가 담당하기 좋은 것은 다음과 같다.

```text
Gameplay State의 소유권
서버 권한 검증
Replication
Component 생성
Delegate/RPC 선언
재사용되는 Gameplay API
복잡한 Control Flow
```

예:

```cpp
UCLASS()
class DONTMELT_API ADMPlayerCharacter
    : public ACharacter
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable)
    void StartSprint();

protected:
    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly
    )
    TObjectPtr<UHealthComponent>
        HealthComponent;
};
```

여기서 C++은:

```text
"Player Character가 어떤 기능과 API를 갖는가?"
```

를 정의한다.

## Blueprint Child가 소유할 것: Content Iteration과 Designer-facing Defaults

Blueprint Child는 같은 Native Type을 기반으로 다른 Content를 빠르게 구성하는 데 강하다.

예:

```text
BP_DMPlayerCharacter
├─ Skeletal Mesh
├─ Animation Blueprint
├─ Material
├─ Sound
├─ Effect
└─ C++에서 노출한 Default Value
```

예:

```cpp
UPROPERTY(EditDefaultsOnly)
float WalkSpeed = 400.0f;
```

C++은 "`WalkSpeed라는 설정이 존재한다`"는 API/Schema를 정의하고, Blueprint Child는 프로젝트 Content에 맞는 값을 지정할 수 있다.

이렇게 하면:

```text
Programmer
→ 구조와 Constraint 관리

Designer / Artist / Programmer
→ Asset과 Default를 빠르게 반복 조정
```

할 수 있다.

## 성능만으로 역할을 나누지 않는다

Epic Blueprint Best Practices에서는 복잡한 Math나 매 Tick 많은 Operation처럼 성능에 민감한 작업은 Native C++로 옮기는 것을 고려할 수 있다고 설명한다.

하지만 이것은 **유일한 기준이 아니다.**

Blueprint도:

```text
Event-driven Gameplay
Prototype
Content-specific Behavior
Designer Iteration
```

에 충분히 적합할 수 있다.

반대로 C++을 선택하는 이유도 단순 성능뿐 아니라:

```text
API Ownership
Static Type Safety
Source Review
Reuse
Network Rule 중앙화
Complexity 관리
```

가 될 수 있다.

따라서:

```text
C++ = 빠른 코드
Blueprint = 느리지만 편한 설정
```

으로 단순화하지 않는다.

## Reparent는 Class 관계 자체를 바꾸는 작업이다

Blueprint의 Parent Class를 변경하면:

```text
BP_MyCharacter
Parent = AOldCharacter
        ↓ Reparent
Parent = ANewCharacter
```

가 된다.

이때 기존 Blueprint가 사용하던:

```text
Property
Function
Component
Event Override
```

가 새 Parent에 없으면 Compile Error나 Broken Node가 발생할 수 있다.

따라서 Reparent 후에는:

```text
1. Blueprint Compile
2. Components Tree
3. Inherited Property
4. Event/Function Reference
5. Class Defaults
```

를 다시 확인한다.

## Native Component와 Blueprint Component를 중복 생성하지 않는다

실제 Blueprint → C++ 전환 과정에서 주의할 부분이다.

Blueprint Child에 이미 `BoxComponent`가 존재하는데 Native Parent Constructor에서:

```cpp
BoxComponent =
    CreateDefaultSubobject<UBoxComponent>(
        TEXT("BoxComponent")
    );
```

를 새로 만들면:

```text
Inherited Native Component
+
Blueprint가 직접 만든 Component
```

가 동시에 Components Tree에 존재할 수 있다.

이 문제는 "`같은 이름을 쓰면 Blueprint 설정이 C++ Component로 자동 이전된다`"고 기대해서 해결되지 않는다.

Migration 시에는:

```text
1. 어느 Layer가 Component Creation을 소유할지 결정
2. C++ Native Component 생성
3. Blueprint Components Tree 확인
4. 기존 BP-only Component 제거
5. 필요한 Asset/Default를 Native Component에 다시 설정
6. 동작 검증
```

순으로 작업한다.

## 역할 경계의 목표

좋은 Native Parent / Blueprint Child 구조는:

```text
C++를 많이 쓰는 것
```

자체가 목표가 아니다.

목표는:

```text
Native Parent
→ 안정적인 공통 Contract

Blueprint Child
→ 변동이 잦은 Content와 Default
```

가 되도록 만드는 것이다.

예:

```text
ADMPlayerCharacter
→ Health Component 존재
→ Damage API
→ Network Rule

BP_DMPlayerCharacter
→ 어떤 Mesh를 쓸지
→ 어떤 AnimBP를 쓸지
→ Default 수치가 얼마인지
```

이 구조면 Gameplay Rule을 바꿀 때 모든 Blueprint Graph를 찾아 수정할 필요가 없고, Asset을 바꿀 때 C++을 다시 컴파일할 필요도 줄어든다.

## 정리

- Blueprint Class는 Native C++ `UCLASS`를 Parent로 상속할 수 있다.
- C++ 상속 관계와 Blueprint Reflection 노출은 별개의 문제다.
- C++ Parent는 Core Logic/API Ownership, Blueprint Child는 Content Iteration과 Designer-facing Defaults를 담당하는 구조가 유용하다.
- 역할 분리는 단순 "`C++은 빠르고 BP는 느리다`"가 아니라 변경 주체, 재사용성, Network/State Ownership, Content Iteration을 기준으로 판단한다.

## 관련 개념

- C++ 상속
- UCLASS / UPROPERTY / UFUNCTION
- CDO
- Default Subobject
- Blueprint Defaults
- Reflection Exposure

## 추가로 확인할 내용

- Native Parent와 BP Child가 각각 소유하는 Component 목록 정리
- Reparent 전/후 Blueprint Compile 결과 비교
- C++ Property Default와 Blueprint Override 값의 우선관계 확인
