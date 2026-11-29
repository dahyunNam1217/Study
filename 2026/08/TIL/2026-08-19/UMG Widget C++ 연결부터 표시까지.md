# UMG Widget: C++ 연결부터 표시까지

## 연결되는 개념

`UPROPERTY와 Property System`에서 `BindWidget`을 이용해 C++ Member와 Widget Blueprint 요소를 연결하는 방법을 다뤘다.

기존에는 다음 정도로 이해했다.

```text
Widget Class
    ↓
CreateWidget(GetWorld(), Class)
    ↓
AddToViewport()
```

하지만 Gameplay UI에서는 **어느 Player의 Widget인지**, **언제 Delegate를 Bind/Unbind할지**, **Widget이 Viewport에서 제거된 뒤 객체가 어떻게 남을 수 있는지**까지 함께 이해해야 한다.

흐름은 다음과 같다.

```text
Widget Class
    ↓
Owning Player 결정
    ↓
CreateWidget
    ↓
Widget Initialization
    ↓
Delegate Binding
    ↓
AddToPlayerScreen / AddToViewport
    ↓
State Update
    ↓
Remove / Destruct
    ↓
Delegate Unbind
```

## UUserWidget과 BindWidget

```cpp
UCLASS()
class UMyHUDWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(
        meta=(BindWidget)
    )
    TObjectPtr<UTextBlock> HPText;

    UPROPERTY(
        meta=(BindWidget)
    )
    TObjectPtr<UProgressBar> HPBar;
};
```

`BindWidget`은 Widget Blueprint의 Widget Tree에 있는 호환되는 Widget과 C++ Property를 연결하기 위해 사용한다.

```text
C++ Property Name
HPText

WBP Widget Name
HPText
```

처럼 연결 대상이 명확해야 한다.

이 Property는 Widget Object를 새로 생성하는 코드가 아니다.

실제 `UTextBlock` / `UProgressBar` 객체는 Widget Blueprint의 Widget Tree에서 생성되고 C++ Member가 이를 참조하게 된다.

## Widget Class와 Widget Instance를 분리한다

```cpp
UPROPERTY(EditDefaultsOnly)
TSubclassOf<UMyHUDWidget> HUDWidgetClass;
```

은:

```text
어떤 종류의 Widget을 만들 것인가?
```

를 저장한다.

실제 생성된 Widget은 별도 Instance다.

```cpp
UPROPERTY()
TObjectPtr<UMyHUDWidget> HUDWidget;
```

구조:

```text
WBP_MyHUD Class
        ↓ CreateWidget
UMyHUDWidget Instance
        ↓
Player Screen에 표시
```

Class Reference와 Object Reference를 혼동하지 않는다.

## Owning Player가 왜 중요한가

Gameplay HUD는 보통 특정 Local Player를 위한 UI다.

Epic API의 `GetOwningPlayer()`는 해당 UI와 연결된 PlayerController를 반환한다.

따라서 PlayerController가 Widget을 만들 때 Owner를 명시하는 구조가 명확하다.

```cpp
void AMyPlayerController::CreateHUD()
{
    if (!IsLocalController() || !HUDWidgetClass || IsValid(HUDWidget))
    {
        return;
    }

    HUDWidget =
        CreateWidget<UMyHUDWidget>(
            this,
            HUDWidgetClass
        );

    if (!HUDWidget)
    {
        return;
    }

    HUDWidget->AddToPlayerScreen();
}
```

이렇게 생성하면 Widget 내부에서:

```cpp
APlayerController* PC =
    GetOwningPlayer();
```

로 자신의 PlayerController를 알 수 있다.

`GetWorld()`만 Context로 넘기는 방식보다 "`이 UI가 누구의 것인가`"를 코드에 명확히 표현할 수 있다.

특히:

```text
Split Screen
Local Multiplayer
Owning Pawn 탐색
Input Mode
```

같은 기능에서 Owning Player 구분이 중요해진다.

> 참고  
> - `Create Widget`의 Owning Player  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/UserInterface/CreateWidget
> - `UUserWidget::GetOwningPlayer`  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/UUserWidget/GetOwningPlayer

## AddToViewport와 AddToPlayerScreen

```cpp
HUDWidget->AddToViewport();
```

는 Widget을 Game Viewport에 추가한다.

```cpp
HUDWidget->AddToPlayerScreen();
```

은 해당 Player에게 할당된 Screen 영역에 Widget을 추가한다.

Gameplay HUD가 특정 Local Player에 속하는 구조라면 `AddToPlayerScreen()`이 의도를 더 명확히 표현할 수 있다.

Epic 문서상 `AddToPlayerScreen`은 게임 Viewport에서 해당 Player 전용 영역에 Widget을 추가한다.

단일 Local Player 프로젝트에서는 둘이 비슷하게 보일 수 있지만, Player Ownership 개념을 문서에서 생략하지 않는다.

## Widget Lifecycle: OnInitialized와 Construct를 구분한다

Epic 문서상:

```text
OnInitialized
= Game Runtime의 non-template UUserWidget Instance에서 한 번

Construct
= Underlying Slate Widget이 Construct된 뒤 호출
= Hierarchy Add/Remove 등에 따라 여러 번 호출될 수 있음
```

C++ 대응 Hook:

```cpp
NativeOnInitialized()
NativeConstruct()
NativeDestruct()
```

따라서 "`Widget의 BeginPlay = NativeConstruct이고 한 번만 실행`"처럼 이해하면 안 된다.

> 참고  
> - `UUserWidget::OnInitialized`  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/UUserWidget/OnInitialized
> - `UUserWidget::Construct`  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/UUserWidget/Construct

## Delegate를 어디서 Bind할 것인가

### Widget Object가 존재하는 동안 한 번만 필요한 Binding

예:

```text
Widget Object와 동일 Lifetime을 가진
BindWidget Button Callback
```

같은 1회 초기화 작업은 `NativeOnInitialized()`를 검토할 수 있다.

```cpp
void UMyHUDWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    // Widget Object 기준 1회 초기화
}
```

Epic 문서도 one-time callback binding 같은 작업에 OnInitialized를 사용할 수 있다고 안내한다.

### Slate 위젯 수명에 맞춘 Binding

Gameplay State Event를:

```text
Slate 위젯이 살아 있는 동안 구독
```

하려면 `NativeConstruct / NativeDestruct`를 한 쌍으로 사용할 수 있다.

```cpp
void UMyHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    BindGameplayState();
}
```

```cpp
void UMyHUDWidget::NativeDestruct()
{
    UnbindGameplayState();

    Super::NativeDestruct();
}
```

중요한 것은 **Bind와 Unbind Policy가 서로 맞아야 한다는 것**이다.

## NativeConstruct 중복 Binding 문제

Widget이 Viewport에 다시 추가되어 Construct가 반복될 수 있다. 이 예제에서는 같은 컴포넌트와 콜백의 중복 등록을 피하려고 `AddUniqueDynamic()`을 사용한다.

앞 예제처럼 `NativeDestruct()`에서 `UnbindGameplayState()`를 호출하고, Pawn이 바뀔 때도 기존 구독을 먼저 해제한다. 아래 재바인딩 예제에서 두 경로가 같은 해제 함수를 쓴다.

또는 "`이 Widget Object Lifetime 전체에서 딱 한 번 Bind`"가 실제 의도라면 `NativeOnInitialized()`를 사용하는 편이 더 자연스러울 수 있다.

즉:

```text
무조건 NativeConstruct Bind
```

가 아니라 **Binding의 Lifetime을 먼저 결정**한다.

## Owning Pawn에서 Gameplay State 찾기

이 예제는 Widget이 Pawn의 컴포넌트를 소유하지 않는 경우다. 헤더에 `TWeakObjectPtr<UHealthComponent> BoundHealthComponent;`를 두고, 변경 알림 Delegate와 `UFUNCTION() void HandleHealthChanged(float CurrentHealth, float MaxHealth);`의 인자 순서를 맞춘다.

```cpp
void UMyHUDWidget::BindGameplayState()
{
    APawn* Pawn = GetOwningPlayerPawn();
    UHealthComponent* Next = IsValid(Pawn)
        ? Pawn->FindComponentByClass<UHealthComponent>()
        : nullptr;
    if (!IsValid(Next))
    {
        UnbindGameplayState();
        return;
    }

    if (BoundHealthComponent.Get() != Next)
    {
        UnbindGameplayState();
        BoundHealthComponent = Next;
    }

    Next->OnHealthChanged.AddUniqueDynamic(this, &UMyHUDWidget::HandleHealthChanged);
    HandleHealthChanged(Next->GetCurrentHealth(), Next->GetMaxHealth());
}

void UMyHUDWidget::UnbindGameplayState()
{
    if (UHealthComponent* Previous = BoundHealthComponent.Get())
    {
        Previous->OnHealthChanged.RemoveDynamic(this, &UMyHUDWidget::HandleHealthChanged);
    }

    BoundHealthComponent.Reset();
}
```

여기서 Widget은 자신의 `OwningPlayer`를 기준으로 Pawn을 찾는다.

하지만 Pawn이 Respawn되어 바뀔 수 있는 게임에서는:

```text
Widget 생성 시 Pawn 1회 검색
```

만으로 충분하지 않을 수 있다.

그 경우 Owning Player의 Pawn 변경을 알리는 경로에서 `BindGameplayState()`를 다시 호출한다. 같은 컴포넌트라면 구독을 중복 등록하지 않고 현재 값만 다시 표시한다. 아직 Pawn이나 컴포넌트가 없다면 기존 구독을 해제한다. Pawn이 준비되기 전 HUD가 보여야 한다면 빈 상태의 표시 정책도 정한다.

## 처음 표시할 때 현재 State를 직접 동기화한다

Delegate를 등록하기 전에 발생한 변경 알림은 소급해서 받지 않는다. 위의 `BindGameplayState()`는 대상이 바뀌면 이전 구독을 해제한 뒤 `BoundHealthComponent`를 교체한다. 이어서 새 대상에 `AddUniqueDynamic()`으로 등록하고 해당 대상의 현재 체력과 최대 체력을 읽어 `HandleHealthChanged()`를 한 번 호출한다. 같은 대상에 다시 연결해도 구독을 늘리지 않고 표시 값은 갱신한다.

이렇게 해야 Widget 생성 전에 이미 Health가 변경된 경우에도 UI가 최신 State를 표시한다.

```text
Delegate
= 변화 알림

Getter
= 현재 상태
```

두 역할을 분리한다.

## RemoveFromParent는 UObject 삭제와 동일하지 않다

```cpp
HUDWidget->RemoveFromParent();
```

는 Widget을 Parent/Viewport에서 제거한다.

Epic 문서에서도 Viewport나 Player Screen에 추가된 Widget을 해당 Container에서 제거한다고 설명한다.

하지만:

```text
RemoveFromParent()
= C++ delete
```

가 아니다.

`HUDWidget`에 Strong UObject Reference가 남아 있다면 Widget UObject Instance는 계속 존재할 수 있다.

따라서:

```cpp
HUDWidget->RemoveFromParent();
HUDWidget = nullptr;
```

처럼 참조 정책을 명확히 하고, 필요하다면 GC가 이후 객체 Lifetime을 정리하도록 한다.

> 참고  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/UWidget/RemoveFromParent

## 전체 흐름 정리

- **Widget 객체 초기화** — `CreateWidget(this, HUDWidgetClass)`로 Owning Player가 있는 UUserWidget을 초기화한다. 런타임의 `NativeOnInitialized()`는 Widget 인스턴스당 한 번의 초기화에 사용한다.
- **화면 배치** — `AddToPlayerScreen()`으로 해당 플레이어 화면에 배치하고, `RemoveFromParent()`로 부모에서 제거한다.
- **Slate 수명** — 내부 Slate 위젯이 구성될 때 `NativeConstruct()`, 해제될 때 `NativeDestruct()`가 호출된다. 화면에 다시 배치하는 과정에서 Slate가 재구성되면 Construct가 반복될 수 있다. 화면 배치·제거 호출이 언제나 Slate 구성·해제의 고정 시점을 뜻하지는 않는다.
- **게임플레이 구독** — 이 예제는 Construct에서 바인딩하고 현재 값을 한 번 읽는다. Pawn이 바뀌면 재바인딩하고 Destruct에서 현재 구독을 해제한다.

단, `NativeOnInitialized`와 `NativeConstruct`의 정확한 사용은 "`어떤 Lifetime 동안 Binding이 유효해야 하는가`"를 기준으로 선택한다.

## 정리

- Gameplay Widget은 `CreateWidget` 시 Owning Player를 명확히 지정하는 것이 Player-specific UI 구조를 이해하는 데 중요하다.
- `AddToViewport`와 `AddToPlayerScreen`은 Player Ownership 관점에서 의미가 다를 수 있다.
- `OnInitialized`는 Widget Object 기준 one-time 초기화 Hook이고, `Construct/Destruct`는 Slate Hierarchy 상태에 따라 여러 번 발생할 수 있다.
- `NativeConstruct`에서 Delegate를 Bind한다면 `NativeDestruct`에서 Unbind하는 Lifetime 정책을 함께 설계한다.

## 관련 개념

- UPROPERTY / BindWidget
- Class Reference / Object Reference
- UObject GC
- [Delegate](../../../07/TIL/2026-07-31/Unreal%20Delegate%EC%9D%98%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- NativeOnInitialized
- AddToPlayerScreen
- RemoveFromParent
- HealthComponent

## 추가로 확인할 내용

- Widget을 Remove/Add 반복하며 NativeConstruct 호출 횟수 로그 확인
- Delegate 중복 Binding 여부 확인
- Respawn 후 `GetOwningPlayerPawn()`이 새 Pawn으로 바뀌었을 때 Health Binding 갱신
