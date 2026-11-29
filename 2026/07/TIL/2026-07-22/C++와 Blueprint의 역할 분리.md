# C++와 Blueprint의 역할 분리

## 연결되는 개념

`C++ 클래스와 Blueprint 상속 구조`에서 Native Parent와 Blueprint Child가 하나의 Class 계층으로 연결된다는 것을 정리했다.

기능을 구현할 때는:

```text
무엇을 C++에 둘 것인가?
무엇을 Blueprint에 남길 것인가?
```

를 판단하는 기준을 정리한다.

기존에는:

```text
C++ = 핵심/성능
Blueprint = 설정/간단 로직
```

정도로 정리했지만, 이 기준만으로는 실제 프로젝트의 Boundary를 결정하기 어렵다.

판단 기준은 네 가지다.

```text
Core Logic / API Ownership
State Ownership
Content Iteration
Designer-facing Defaults
```

> 참고  
> Epic Games - Exposing C++ to Blueprints  
> https://dev.epicgames.com/documentation/unreal-engine/exposing-cplusplus-to-blueprints-visual-scripting-in-unreal-engine  
>
> Epic Games - Blueprint Best Practices  
> https://dev.epicgames.com/documentation/unreal-engine/blueprint-best-practices-in-unreal-engine

## 판단 기준 1: Core Logic과 API Ownership

여러 Class에서 공통으로 사용하거나, 잘못된 호출을 제한해야 하거나, Network Rule과 연결되는 기능은 C++ API로 소유하는 편이 명확하다.

아래 가드는 서버에서 생성한 복제 Actor를 전제로 한다. `HasAuthority()`는 Actor의 로컬 역할을 검사하므로 클라이언트가 직접 만든 비복제 Actor에서도 참일 수 있다.

예:

```cpp
UFUNCTION(BlueprintCallable)
void ApplyGameplayDamage(float Damage);
```

내부:

```cpp
void UHealthComponent::
ApplyGameplayDamage(float Damage)
{
    if (!GetOwner() ||
        !GetOwner()->HasAuthority())
    {
        return;
    }

    // Health Rule
}
```

Blueprint는 이 API를 사용할 수 있지만:

```text
Health가 어떤 범위인지
누가 값을 바꿀 수 있는지
Server 검증을 어디서 하는지
```

는 C++이 소유한다.

## 판단 기준 2: State Owner

State가 어디에 있는지도 중요한 기준이다.

잘못된 예:

```text
C++ HealthComponent.CurrentHealth
+
Blueprint Character.CurrentHealth
+
Widget HP
```

가 각각 실제 상태처럼 존재하면 Source of Truth가 여러 개가 된다.

더 명확한 구조:

```text
C++ HealthComponent
→ CurrentHealth의 Source of Truth

Blueprint
→ 필요 시 C++ API 호출

Widget
→ 상태 표시
```

즉 C++/BP 역할 분리는 파일 위치보다 **State Ownership을 하나로 유지하는 것**이 먼저다.

## 판단 기준 3: Content Iteration

다음 값들은 Gameplay Rule이라기보다 Content 구성에 가깝다.

```text
Mesh
Anim Blueprint
Niagara Effect
Sound
Material
Montage
```

C++에서 Asset Path를 하드코딩할 수도 있지만, Content가 자주 교체되는 프로젝트에서는 Blueprint Child나 Data Asset에 노출하는 것이 반복 작업에 유리하다.

```cpp
UPROPERTY(
    EditDefaultsOnly,
    Category="Effects"
)
TObjectPtr<UNiagaraSystem> HitEffect;
```

C++:

```text
HitEffect가 언제 실행되는가?
```

를 결정한다.

Blueprint:

```text
실제로 어떤 Effect Asset인가?
```

를 결정한다.

## 판단 기준 4: Designer-facing Defaults

기획/밸런싱 과정에서 반복해서 바뀌는 값은 C++에 숫자로 고정하기보다 조정 가능한 Default로 노출한다.

```cpp
UPROPERTY(
    EditDefaultsOnly,
    BlueprintReadOnly,
    Category="Movement"
)
float SprintSpeed = 700.0f;
```

이때:

```text
Sprint라는 기능과 속도 적용 규칙
→ C++

실제 SprintSpeed 값
→ Blueprint Default / Data
```

로 역할을 나눌 수 있다.

## 구조 예시 — 변경 전: Blueprint가 구조와 설정을 동시에 소유

Blueprint → C++ 전환 과정에서 실제로 발생할 수 있었던 구조:

```text
BP Actor
├─ Box Component 직접 생성
├─ Static Mesh 직접 생성
├─ Overlap Event
└─ Gameplay 처리
```

이 상태에서 Native C++ Parent에 같은 Component를 추가하면:

```text
C++ Native Box
+
Blueprint 기존 Box
```

가 동시에 존재하는 문제가 발생한다.

이 문제는 "`Blueprint가 느리다`"와 관계가 없다.

핵심 문제는:

```text
Component Creation의 Owner가
C++과 Blueprint 양쪽에 존재
```

했다는 것이다.

## 구조 예시 — 변경 후: 구조는 C++, Content는 Blueprint

전환 방향:

```cpp
AMyPickup::AMyPickup()
{
    CollisionBox =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("CollisionBox")
        );

    SetRootComponent(CollisionBox);

    StaticMesh =
        CreateDefaultSubobject<
            UStaticMeshComponent>(
            TEXT("StaticMesh")
        );

    StaticMesh->SetupAttachment(
        CollisionBox
    );
}
```

이후 Blueprint Child:

```text
BP_MyPickup
├─ Native CollisionBox
├─ Native StaticMesh
│
└─ Blueprint Default
   ├─ Mesh Asset
   ├─ Material
   ├─ Collision Size
   └─ Content-specific Value
```

로 정리한다.

기존 BP-only Component는 필요 여부를 확인한 뒤 제거한다.

이렇게 하면:

```text
Component 구조/API
→ C++

Asset/Default
→ Blueprint
```

라는 Boundary가 생긴다.

## Event도 "Blueprint Event면 BP에 남긴다"가 아니다

예를 들어 Overlap이 있다고 해서:

```text
OnBeginOverlap
→ Blueprint에 두는 Event
```

라고 결정하지 않는다.

질문:

```text
Overlap 이후 무엇을 하는가?
```

### Gameplay State를 변경

```text
Collectible 획득
Health 변경
Server State 변경
```

→ C++ Gameplay Logic 후보

### Content-specific 연출

```text
Particle
Sound
Timeline
Level-specific Presentation
```

→ Blueprint Event/Implementable Event 후보

예:

```cpp
UFUNCTION(
    BlueprintImplementableEvent
)
void BP_OnCollected();
```

C++:

```text
Collect Rule
Save State
Destroy/Disable 조건
```

Blueprint:

```text
Effect
Sound
Presentation
```

처럼 Hook을 제공할 수 있다.

## BlueprintNativeEvent를 쓰는 경우

기본 동작은 C++에서 제공하지만 Child Blueprint가 일부 Customization할 수 있어야 한다면:

```cpp
UFUNCTION(
    BlueprintNativeEvent
)
void OnStateChanged();
```

구조를 사용할 수 있다.

```text
C++ default implementation 존재
+
Blueprint override 가능
```

이것은 "`C++냐 BP냐 하나만 선택`"이 아니라 **API Boundary를 C++이 정의하고 BP에 Extension Point를 제공**하는 방식이다.

## 성능은 언제 기준이 되는가

Epic 문서에서는 Blueprint에서 많은 Operation이나 복잡한 Math를 Tick마다 실행하는 경우 Native C++ 이전을 고려하라고 안내한다.

따라서:

```text
High-frequency
Complex Calculation
대량 Iteration
```

은 성능상의 C++ 후보가 될 수 있다.

하지만 저빈도 Event Logic이라면 성능 차이만으로 C++ 이전을 결정하는 것은 근거가 약하다.

먼저:

```text
Ownership
Maintainability
Network
Reuse
Team Workflow
```

를 보고, 실제 Bottleneck이면 Profiling 후 성능 최적화를 한다.

## 최종 Decision Table

| 질문 | C++ 쪽 | Blueprint 쪽 |
|---|---|---|
| State의 Source of Truth인가? | O | 보통 Consumer/Override |
| Server Authority Rule인가? | O | 제한적 |
| 여러 Class가 재사용할 API인가? | O | 경우에 따라 |
| 복잡한 고빈도 계산인가? | O | Profile 후 판단 |
| Mesh/Material/Animation Asset인가? | 보통 노출만 | O |
| 반복 튜닝하는 Default인가? | Schema/Range 정의 | O |
| Content-specific 연출인가? | Hook 제공 | O |
| Designer가 빠르게 Variation을 만들어야 하는가? | Base API | O |

## 정리

- C++/Blueprint 역할 분리는 "`성능 좋은 C++ / 느린 BP`"라는 구분보다 API와 State Ownership을 먼저 본다.
- Core Logic, Server Rule, Replication, 재사용 API는 C++이 소유하는 구조가 명확하다.
- Blueprint는 Asset 연결, Content Variation, 반복 Default 튜닝에 강하다.
- 실제 BP→C++ 전환에서 가장 중요한 것은 기존 Blueprint Component와 Native Component의 **책임 중복 제거**다.

## 관련 개념

- Native Parent / Blueprint Child
- [Component Architecture](../../../08/TIL/2026-08-26/ActorComponent%EC%99%80%20Component%20Architecture.md)
- [Reflection](../2026-07-27/Unreal%20Reflection%20System.md)
- State Ownership
- BlueprintNativeEvent
- Designer-facing API

## 추가로 확인할 내용

- 현재 Blueprint Graph 중 State를 직접 소유하는 부분 확인
- Native Component와 BP Component가 중복된 Actor 재검토
- C++ Gameplay Rule / BP Presentation Hook 경계 정리
