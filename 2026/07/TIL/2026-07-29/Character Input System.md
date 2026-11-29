# Character Input System

## 공부하게 된 이유

처음에는 입력을 "W → Axis Mapping → `MoveForward(float)`, Space → Action Mapping → `Jump()`"로 이해했다. 이것은 Legacy Input의 구조이고, UE5에서는 Context 기반 입력과 런타임 키 변경을 위한 Enhanced Input이 기본이다. Legacy에서 왜 Mapping을 썼는지부터 Enhanced Input에서 무엇이 달라졌는지까지 정리했다.

## Legacy Input

```cpp
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &AMyCharacter::MoveForward);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
}
```

| | Axis Mapping | Action Mapping |
|---|---|---|
| 의미 | 연속적인 값 (W = +1, S = -1, 스틱은 중간값) | 버튼 상태 변화 (Pressed, Released) |
| 호출 | 입력이 활성화된 동안 계속 평가돼 0도 받음 | 상태가 바뀔 때만 |
| 예 | 이동, 시점 | 점프, 상호작용, 공격 |

Mapping을 두는 이유는 물리 키와 게임 의미를 떼어 놓기 위해서다. `if (Key == EKeys::W)`처럼 키를 코드에 박으면 입력 장치와 게임 로직이 직접 묶인다. Mapping을 쓰면 W, 게임패드 스틱, 사용자가 바꾼 키가 모두 `Move`라는 의미로 모인다.

## Enhanced Input의 네 요소

| 요소 | 역할 | 예 |
|---|---|---|
| `UInputAction` | 플레이어가 할 수 있는 논리적 행동. bool부터 여러 축 값까지 표현 | `IA_Move`, `IA_Jump` |
| `UInputMappingContext` | 이 상황에서 어떤 물리 입력이 어떤 Action을 일으키는가 | `IMC_Gameplay`: WASD → `IA_Move` |
| `UInputModifier` | 값이 Action에 가기 전에 변환 | Dead Zone, Negate, Swizzle |
| `UInputTrigger` | 언제 Action이 발생한 것으로 볼 것인가 | Pressed, Hold, Tap, Chord |

Mapping Context는 런타임에 추가·제거하고 우선순위를 줄 수 있어서, 걷기·차량·UI 상태마다 입력을 바꾸거나 겹칠 수 있다.

```cpp
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInput)
    {
        return;
    }

    EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
    EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
    EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
    EnhancedInput->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ACharacter::StopJumping);
}

이 바인딩은 버튼을 놓거나 입력 평가가 취소될 때 점프 유지 입력을 끊는 예다. 실제 액션의 Trigger 구성에서 `Completed`·`Canceled` 발생을 확인한다. `JumpMaxHoldTime`이 0보다 큰 경우 해제 처리가 특히 중요하다.

void AMyCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MoveInput = Value.Get<FVector2D>();
    // 이동 방향 계산 후 AddMovementInput
}
```

Mapping Context는 로컬 플레이어의 `UEnhancedInputLocalPlayerSubsystem`에 추가한다. 서버가 모든 플레이어 입력을 한 Context로 관리하는 것이 아니라, **각 로컬 플레이어의 입력 설정**이다.

```cpp
if (APlayerController* PC = Cast<APlayerController>(GetController()))
{
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
    {
        Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }
}
```

## 비교

| | Legacy | Enhanced Input |
|---|---|---|
| 게임 의미 | Mapping 이름 문자열 | `UInputAction` 에셋 |
| 키 연결 | Project Settings | `UInputMappingContext` |
| 상황별 교체 | 제한적 | 런타임 추가·제거·우선순위 |
| 누르기·길게·탭 | Action 이벤트 중심 | Input Trigger |
| Dead Zone·축 변환 | 코드나 설정 | Input Modifier |

## 이후 프로젝트에서 쓴 방식

Don't Melt에서는 평상시 `IMC_Gameplay`, 자세 중에는 `IMC_Pose`로 Context를 바꿨다. 전환 키를 누른 채 Context가 바뀌면 그 키가 새 Context에서 한 번 더 처리되는 문제가 있어 `bIgnoreAllPressedKeysUntilRelease`를 썼다. 음성 입력은 별도 `IMC_Voice`에 두어 로비와 경기에서 같은 키로 동작하게 했다.

## 정리

- Legacy Input은 Axis·Action Mapping으로 물리 키와 게임 로직을 분리한다.
- Enhanced Input은 Action, Mapping Context, Modifier, Trigger로 입력을 데이터 중심으로 구성한다.
- Mapping Context는 로컬 플레이어에 적용하고 상황에 따라 바꾼다.

## 관련 문서

- [입력을 실제 이동으로: AddMovementInput과 CharacterMovementComponent](입력을%20실제%20이동으로%20AddMovementInput과%20CharacterMovementComponent.md)
- [Pawn 입력과 PlayerController 입력](../../../09/TIL/2026-09-23/Pawn%20입력과%20PlayerController%20입력.md)

## 참고 자료

- [Epic Games - Enhanced Input](https://dev.epicgames.com/documentation/en-us/unreal-engine/enhanced-input-in-unreal-engine)
