# Gameplay State와 UI Synchronization

## 연결되는 개념

`Unreal Damage System`에서 Damage Event를 Gameplay State 변화로 연결하는 구조를, `UMG Widget: C++ 연결부터 표시까지`에서는 Widget을 생성하고 화면에 표시하는 구조를 다뤘다.

멀티플레이 환경의 상태 변경과 UI 갱신을 다음 흐름으로 연결해 봤다.

```text
Server Damage 판정
        ↓
HealthComponent가 Health 상태 변경
        ↓
CurrentHealth Replication
        ↓
Client OnRep_CurrentHealth
        ↓
HealthChanged Event
        ↓
Local Widget Callback
        ↓
UI 갱신
```

핵심은 **Health의 Source of Truth와 UI의 표시 책임을 분리하는 것**이다.

## 먼저 상태의 소유자를 정한다

UI Widget이 Health 값을 소유하면 안 된다.

```text
잘못된 구조

Widget
└─ CurrentHealth
```

Widget은 제거되거나 다시 생성될 수 있고, Server Gameplay State의 권한을 가져서도 안 된다.

Health가 `UHealthComponent`의 책임이라면:

```text
UHealthComponent
├─ MaxHealth
├─ CurrentHealth
├─ Damage / Heal 규칙
└─ HealthChanged 알림

UHealthWidget
└─ 전달받은 값을 표시
```

처럼 State Owner와 Presentation을 분리한다.

```text
Source of Truth
= HealthComponent

Presentation
= Widget
```

## Single Player에서의 기본 흐름

```cpp
void UHealthComponent::ApplyDamage(float Amount)
{
    CurrentHealth =
        FMath::Clamp(
            CurrentHealth - Amount,
            0.0f,
            MaxHealth
        );

    OnHealthChanged.Broadcast(
        CurrentHealth,
        MaxHealth
    );
}
```

Widget은 HealthComponent를 구독한다.

```cpp
void UMyHUDWidget::HandleHealthChanged(
    float NewHealth,
    float MaxHealth)
{
    const float Ratio =
        MaxHealth > 0.0f
        ? NewHealth / MaxHealth
        : 0.0f;

    HealthProgressBar->SetPercent(Ratio);

    HPText->SetText(
        FText::AsNumber(NewHealth)
    );
}
```

이 구조에서 HealthComponent는 Widget Class를 알 필요가 없다.

```text
HealthComponent
→ "Health가 바뀌었다"만 알림

Widget
→ 그 알림을 어떤 방식으로 보여줄지 결정
```

## 멀티플레이에서는 Server가 Gameplay State를 변경한다

Health가 경쟁 Gameplay에 영향을 주는 값이라면 일반적으로 Server Authority를 Source of Truth로 둔다.

```text
Client 공격 입력
        ↓
Server에서 Hit / Damage 검증
        ↓
Server Health 변경
```

Client가 자기 `CurrentHealth`를 직접 감소시켜 그것을 Server에 복제하는 구조가 아니다.

Unreal Property Replication은 Server에서 변경된 Replicated Property를 Client Actor Copy로 전달하는 구조다.

> 참고  
> Epic Games, Replicate Actor Properties  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/replicate-actor-properties-in-unreal-engine

## ReplicatedUsing으로 Client에 상태 변경을 알린다

예시:

```cpp
UPROPERTY(
    ReplicatedUsing=OnRep_CurrentHealth
)
float CurrentHealth = 100.0f;
```

이 예시는 모든 머신이 같은 고정 `MaxHealth`를 쓰는 경우다. 서버가 런타임에 최대값을 변경한다면 최대값도 동기화하고, 두 속성의 RepNotify 순서에 기대지 않는 갱신 경로를 둔다.

```cpp
UFUNCTION()
void OnRep_CurrentHealth(
    float OldHealth);
```

Server에서 값이 변경되어 Client에 Replicate되면 Client의 RepNotify가 실행될 수 있다.

```cpp
void UHealthComponent::OnRep_CurrentHealth(
    float OldHealth)
{
    BroadcastHealthChanged();
}
```

Epic 문서에서 `ReplicatedUsing` Property는 Client에 Property가 Replicate될 때 지정한 RepNotify를 호출하는 구조다.

중요한 점:

```text
OnRep
= Server에서 값을 변경하는 함수
```

가 아니라:

```text
Server의 State 변경이 Client에 도착한 뒤
Client-side 반응을 연결하는 Hook
```

이다.

## Server와 Client에서 동일한 UI 알림 경로 만들기

RepNotify는 Remote Client 반응에 유용하지만 Server에서 값을 직접 변경했다고 Server의 OnRep가 항상 같은 방식으로 자동 호출된다고 가정하면 안 된다.

따라서 상태 변경 알림을 별도 함수로 분리할 수 있다.

```cpp
void UHealthComponent::SetCurrentHealth(
    float NewHealth)
{
    if (!GetOwner() ||
        !GetOwner()->HasAuthority())
    {
        return;
    }

    CurrentHealth =
        FMath::Clamp(
            NewHealth,
            0.0f,
            MaxHealth
        );

    BroadcastHealthChanged();
}
```

Client:

```cpp
void UHealthComponent::OnRep_CurrentHealth(
    float OldHealth)
{
    BroadcastHealthChanged();
}
```

공통:

```cpp
void UHealthComponent::BroadcastHealthChanged()
{
    OnHealthChanged.Broadcast(
        CurrentHealth,
        MaxHealth
    );
}
```

이렇게 하면:

```text
Listen Server Local UI
→ Server 상태 변경 경로에서 Event

Remote Client UI
→ Replication → OnRep → Event
```

처럼 UI가 상태 전달 방식을 직접 알 필요가 없다.

실제 프로젝트에서는 Listen Server/Remote Client 각각에서 중복 Broadcast가 생기지 않는지 로그로 검증해야 한다.

## Component Replication도 별도로 확인한다

`UActorComponent`에 Health를 보관한다면 Owner Actor의 Replication뿐 아니라 Component가 Network Replication 대상인지도 확인해야 한다.

예:

```cpp
UHealthComponent::UHealthComponent()
{
    SetIsReplicatedByDefault(true);
}
```

그리고 Property를 Lifetime Replication 목록에 등록한다.

```cpp
void UHealthComponent::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(
        OutLifetimeProps
    );

    DOREPLIFETIME(
        UHealthComponent,
        CurrentHealth
    );
}
```

이 구조를 사용하려면 Owner Actor 역시 Network에서 적절히 Replicate되는 Actor여야 한다.

즉:

```text
UPROPERTY(Replicated)
```

한 줄만으로 모든 Network 상태 동기화가 끝나는 것은 아니다.

## Widget은 Replication을 직접 처리하지 않는다

Widget은 일반적으로 Local UI 객체다.

따라서:

```text
Widget 자체를 Server에서 Replicate
```

하는 방향이 아니라:

```text
Replicated Gameplay State
        ↓
Local Client Actor/Component
        ↓
Local Widget
```

로 연결한다.

이 구조의 장점은 UI가 Network Implementation에 직접 결합되지 않는 것이다.

```text
Health Widget이 알아야 할 것
= Health 값이 변경됨

Health Widget이 몰라도 되는 것
= RPC가 왔는지
= RepNotify가 실행됐는지
= Server가 어떤 Damage 계산을 했는지
```

## Delegate Binding 위치

Widget이 HealthComponent Event를 구독한다고 가정한다.

```cpp
void UMyHUDWidget::BindHealth(
    UHealthComponent* HealthComponent)
{
    if (!HealthComponent)
    {
        return;
    }

    HealthComponent->OnHealthChanged.AddDynamic(
        this,
        &UMyHUDWidget::HandleHealthChanged
    );
}
```

Widget Lifecycle과 Binding Lifecycle을 맞춰야 한다.

예를 들어 `NativeConstruct()`마다 AddDynamic을 호출하면서 기존 Binding을 제거하지 않으면 Widget이 Hierarchy에 다시 들어올 때 중복 Binding이 생길 수 있다.

Epic 문서상 Widget의 Construct는 Slate Widget이 다시 구성될 때 여러 번 호출될 수 있다.

따라서 다음 중 어떤 정책을 사용할지 명확히 한다.

```text
Widget Object Lifetime에 한 번 Bind
→ NativeOnInitialized 후보

Hierarchy에 들어갈 때 Bind
→ NativeConstruct
→ NativeDestruct에서 Unbind
```

## UI 초기값 문제

Delegate 방식에서 자주 놓치는 문제가 있다.

Widget이 만들어지기 전에 이미 Health가 80이었다면:

```text
Health 100 → 80
Broadcast 발생
        ↓
Widget 아직 없음
        ↓
Widget 생성
```

새 Widget은 과거 Broadcast를 받을 수 없다.

따라서 Binding 후 현재 State를 한 번 읽어 초기 UI를 동기화해야 한다.

```cpp
void UMyHUDWidget::InitializeHealthDisplay()
{
    if (!HealthComponent)
    {
        return;
    }

    HandleHealthChanged(
        HealthComponent->GetCurrentHealth(),
        HealthComponent->GetMaxHealth()
    );
}
```

Event는 **변화 알림**이고, 현재 값은 **State**다.

```text
State
= 언제든 읽을 수 있어야 함

Event
= 변화가 발생했다는 알림
```

둘을 구분해야 UI 생성 시점에 관계없이 올바른 값을 표시할 수 있다.

## 전체 흐름

```text
[Server]
Hit 검증
    ↓
ApplyDamage / Gameplay Damage
    ↓
HealthComponent
    ↓
CurrentHealth 변경
    ↓
Replicated Property

[Remote Client]
CurrentHealth 수신
    ↓
OnRep_CurrentHealth
    ↓
OnHealthChanged.Broadcast

[Local UI]
Widget이 HealthComponent Event 구독
    ↓
HandleHealthChanged
    ↓
ProgressBar / Text 갱신
```

Widget 생성 시에는:

```text
Bind
    ↓
현재 Health 직접 조회
    ↓
초기 UI 동기화
```

까지 수행한다.

## 정리

- Health의 Source of Truth는 Widget이 아니라 Gameplay State를 소유하는 HealthComponent에 둔다.
- 멀티플레이에서는 Server가 Health를 변경하고 Replicated Property를 통해 Client 상태를 동기화하는 구조가 기본이다.
- `ReplicatedUsing`의 `OnRep`는 Client에 State가 도착한 뒤 Local 반응을 연결하는 Hook으로 사용할 수 있다.
- HealthComponent는 `Delegate`로 상태 변경을 알리고 Widget은 이를 구독해 Presentation만 담당한다.

## 관련 개념

- [Unreal Damage System](../../../07/TIL/2026-07-29/Unreal%20Damage%20System.md)
- [Component 기반 책임 분리](../2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md)
- [Replication](../../../07/TIL/2026-07-14/Replication%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- [Delegate](../../../07/TIL/2026-07-31/Unreal%20Delegate%EC%9D%98%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- ReplicatedUsing
- OnRep
- HealthComponent
- NativeConstruct

## 추가로 확인할 내용

- Listen Server와 Remote Client에서 HealthChanged 호출 횟수 비교
- Widget이 Damage 발생 후 늦게 생성되어도 초기 Health가 맞는지 검증
- HealthComponent Replication 설정 누락 시 Client UI가 어떻게 달라지는지 확인
