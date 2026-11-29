# Delegate 등록/해제 Lifecycle

## 이전 학습과의 연결

`AddDynamic과 Dynamic Delegate`, `AddUObject와 FDelegateHandle`에서 Delegate를 등록하고 제거하는 API를 정리했다.

이어서 확인할 질문은 다음과 같다.

```text
"언제 Bind하고 언제 Unbind해야 하는가?"
```

를 다룬다.

기존에는:

```text
Bind = BeginPlay
Unbind = EndPlay
```

라는 규칙으로 단순화했지만, 실제로는 **구독자의 종류와 구독 관계가 유효해야 하는 기간**에 따라 Lifecycle Hook이 달라진다.

## 핵심 원칙

Delegate Lifecycle에서 먼저 정해야 할 것은 함수 이름이 아니다.

```text
Subscription Lifetime
= 이 객체가 이 Event에 반응해야 하는 기간
```

이를 먼저 정한 뒤 Actor/Component/Widget Lifecycle에서 적절한 Hook을 고른다.

```text
Subscriber 생성
        ↓
Event Source 사용 가능
        ↓
Bind
        ↓
Subscription 유효 기간
        ↓
더 이상 반응하면 안 됨
        ↓
Unbind
```

## Actor의 경우

Actor가 Gameplay에 존재하는 동안 다른 Runtime Object의 Event를 구독한다고 가정한다.

```cpp
void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    BindEvents();
}
```

```cpp
void AMyActor::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    UnbindEvents();

    Super::EndPlay(EndPlayReason);
}
```

이 경우:

```text
Play에 참여하는 기간
=
Subscription Lifetime
```

이라면 `BeginPlay / EndPlay`가 자연스럽다.

하지만 항상 그런 것은 아니다.

예:

```text
Target Actor와 가까이 있을 때만 Event 구독
```

이라면:

```text
BeginOverlap → Bind
EndOverlap → Unbind
```

가 더 정확한 Lifetime일 수 있다.

## Component의 경우

Component는 Actor보다 더 다양한 Registration/Activation 상태를 가질 수 있다.

예를 들어 Owner와 함께 Gameplay를 시작한 뒤 계속 구독한다면:

```cpp
void UMyComponent::BeginPlay()
{
    Super::BeginPlay();
    BindEvents();
}
```

```cpp
void UMyComponent::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    UnbindEvents();
    Super::EndPlay(EndPlayReason);
}
```

가 가능하다.

반면 Event Source가 Component Registration과 직접 연결된다면:

```text
OnRegister / OnUnregister
```

같은 Lifecycle Hook이 의미상 더 맞을 수 있다.

또 Component Activation 상태에 따라:

```text
OnComponentActivated
OnComponentDeactivated
```

기간만 Event를 듣는 구조도 가능하다.

`OnRegister`와 `OnUnregister`는 등록 수명에 맞춰 재정의하는 가상 함수다. `OnComponentActivated`와 `OnComponentDeactivated`는 활성 상태 변화를 구독하는 Delegate다. 구독 범위에 맞춰 해제 지점을 정한다.

핵심:

```text
Component이므로 무조건 BeginPlay/EndPlay
```

가 아니라:

```text
이 Subscription이
Registration Lifetime인가?
Play Lifetime인가?
Activation Lifetime인가?
```

를 먼저 결정한다.

## Widget의 경우

Widget은 Actor Lifecycle과 다르다.

`UUserWidget`은 Viewport/Hierarchy에서 제거됐다가 같은 UObject Instance가 다시 사용될 수 있다.

Epic 문서상 `Construct`는 Underlying Slate Widget이 구성될 때 호출되고 **여러 번 실행될 수 있다.**

따라서:

```cpp
void UMyWidget::NativeConstruct()
{
    Super::NativeConstruct();

    Source->OnChanged.AddDynamic(
        this,
        &UMyWidget::HandleChanged
    );
}
```

만 있고 Unbind가 없다면 Widget 재추가 시 중복 Binding이 발생할 수 있다.

Hierarchy에 들어와 있는 동안만 Event를 들을 의도라면:

```cpp
void UMyWidget::NativeConstruct()
{
    Super::NativeConstruct();
    BindEvents();
}
```

```cpp
void UMyWidget::NativeDestruct()
{
    UnbindEvents();
    Super::NativeDestruct();
}
```

처럼 짝을 맞춘다.

반대로 Widget UObject Instance Lifetime 동안 **한 번만 Binding할 Event**라면 `NativeOnInitialized()`를 검토할 수 있다.

즉 Widget에서는:

```text
NativeOnInitialized
vs
NativeConstruct / NativeDestruct
```

를 Subscription Lifetime에 따라 선택해야 한다.

## Event Source와 Subscriber 중 누가 더 오래 사는가

Delegate 문제가 생기는 핵심 질문이다.

### Source가 더 오래 사는 경우

```text
GameInstance / Subsystem
        ↓ Event 보유

Level Actor
        ↓ Subscribe
```

Level Actor는 Event Source보다 먼저 사라질 수 있다.

따라서 Actor Subscription 종료 시점이 중요하다.

### Subscriber가 더 오래 사는 경우

```text
PlayerController
        ↓ Subscribe

Pawn
        ↓ Event Source
        ↓ Respawn 시 교체
```

여기서는 Subscriber가 살아 있어도 Event Source 자체가 바뀐다.

따라서 Pawn Possession/Respawn 때:

```text
Old Pawn Unbind
        ↓
New Pawn Bind
```

정책이 필요하다.

즉 "`Subscriber EndPlay에서만 Unbind`"로는 충분하지 않을 수 있다.

## AddUObject의 Weak Binding이 Lifecycle 설계를 대체하지 않는다

Epic 공식 문서에서 `AddUObject`는 Object를 Weak Reference로 보관하고, Multicast Broadcast는 Expired Object를 제외한다.

따라서:

```text
Unbind를 안 하면
무조건 Destroy된 UObject를 호출해서 Crash
```

라고 단정하면 안 된다.

하지만 Lifecycle 관점에서는 여전히 Unbind가 중요하다.

예:

```text
객체는 살아 있음
하지만 더 이상 이 Event를 듣지 않아야 함
```

이런 경우 Weak Reference는 아무 도움도 주지 않는다.

또 중복 Binding, 불필요한 Invocation List Entry, 잘못된 State 반응도 발생할 수 있다.

즉:

```text
Memory Safety
≠
Subscription Correctness
```

다.

## Dynamic Binding도 Lifecycle이 필요하다

`AddDynamic()` 역시 등록 API일 뿐 Lifetime Policy를 자동 결정하지 않는다.

```cpp
Source->OnChanged.AddDynamic(
    this,
    &UMyWidget::HandleChanged
);
```

다음 상황을 반드시 생각한다.

```text
이 함수가 여러 번 실행될 수 있는가?
같은 Binding이 중복 등록될 수 있는가?
언제 이 Callback이 더 이상 필요 없는가?
```

필요 시:

```cpp
Source->OnChanged.RemoveDynamic(
    this,
    &UMyWidget::HandleChanged
);
```

로 관계를 끝낸다.

## 중복 등록 Debugging

문제:

```text
한 번 Event 발생
→ Callback이 2번 호출
```

확인 순서:

```text
1. Bind 함수가 몇 번 호출됐는가?
2. 같은 Object/Function이 중복 등록됐는가?
3. Unbind 경로가 실제 실행됐는가?
4. Level Travel / Widget Re-add / Reconnect 후 Binding 수가 증가하는가?
5. Event 자체가 2번 Broadcast된 것은 아닌가?
```

중요한 것은:

```text
Callback 2회
= Delegate Binding 중복
```

이라고 바로 확정하지 않는 것이다.

Broadcast가 실제로 두 번 발생했을 수도 있다.

따라서:

```text
Bind 로그
Broadcast 로그
Callback 로그
```

를 분리해서 확인한다.

## 선택표

|Object/관계|Bind 후보|Unbind 후보|
|-|-|-|
|Actor의 Play 기간|`BeginPlay`|`EndPlay`|
|Component의 Play 기간|`BeginPlay`|`EndPlay`|
|Component Registration 기간|`OnRegister`|`OnUnregister`|
|Component Activation 기간|Activate Hook|Deactivate Hook|
|Widget Object에서 1회|`NativeOnInitialized`|Source 교체/Widget Lifetime 정책에 따라|
|Widget Hierarchy 기간|`NativeConstruct`|`NativeDestruct`|
|Pawn 교체 관계|Possess/New Pawn Bind|Old Pawn Unbind|
|Overlap 동안만|BeginOverlap|EndOverlap|

이 표를 규칙이 아니라 **Subscription Lifetime 설계 후보**로 사용한다.

## 정리

* Delegate Binding 위치는 무조건 `BeginPlay`, Unbind는 무조건 `EndPlay`가 아니다.
* 먼저 "`이 Event를 언제부터 언제까지 들어야 하는가`"라는 Subscription Lifetime을 정한다.
* Actor, Component, Widget은 Lifecycle이 다르므로 같은 Binding 규칙을 적용하면 안 된다.
* `AddUObject`의 Weak Binding은 Expired UObject 호출 문제를 줄이지만 Semantic Subscription Lifetime을 대신하지 않는다.
* 중복 Callback이 발생하면 Binding 횟수, Broadcast 횟수, Callback 횟수를 분리해서 로그로 확인한다.
* Source와 Subscriber 중 어느 쪽이 더 오래 사는지도 Binding 재설계의 핵심 조건이다.

## 추가로 확인할 내용

* [ ] Actor / Component / Widget별 실제 Bind/Unbind 로그 비교
* [ ] Host 재접속 테스트에서 Binding 수가 증가하는지 확인
* [ ] Widget Remove/Add 반복 시 Callback이 중복되는지 확인
