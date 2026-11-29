# 입력을 실제 이동으로: AddMovementInput과 CharacterMovementComponent

## 연결되는 개념

`Character Input System`에서 입력이 `Move` 같은 Gameplay 의미로 변환되어 Character 함수까지 전달되는 과정을 정리했다. 여기서는 그 입력값이 `AddMovementInput()`을 거쳐 실제 Character 이동으로 이어지는 내부 흐름을 정리했다.

기존에는 이동을 다음처럼 단순하게 이해하기 쉬웠다.

```text
이동량 = 입력값 × MaxWalkSpeed × DeltaTime
```

하지만 `ACharacter`의 이동은 이 공식 하나로 결정되지 않는다.

```text
Input
    ↓
AddMovementInput
    ↓
Pending Input Vector
    ↓
CharacterMovementComponent
    ↓
Acceleration / Velocity 계산
    ↓
Movement Mode / Friction / Braking / Gravity
    ↓
Collision을 고려한 실제 이동
```

`MaxWalkSpeed`와 `DeltaTime`은 이 과정에 영향을 주는 요소지만, 최종 위치를 직접 결정하는 단일 공식은 아니다.

> 참고  
> - Epic Games, `APawn::AddMovementInput`  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/APawn/AddMovementInput
> - Epic Games, `UCharacterMovementComponent`  
>   https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/UCharacterMovementComponent

## AddMovementInput은 위치를 직접 변경하지 않는다

```cpp
void AMyCharacter::MoveForward(float Value)
{
    AddMovementInput(GetActorForwardVector(), Value);
}
```

`AddMovementInput()`의 역할은 다음 두 정보를 전달하는 것이다.

```text
WorldDirection
= 어느 World 방향으로 이동하려는가?

ScaleValue
= 그 방향 입력의 크기는 얼마인가?
```

예를 들어:

```cpp
AddMovementInput(Direction, 1.0f);
```

은 정방향 입력이고,

```cpp
AddMovementInput(Direction, -1.0f);
```

은 반대 방향 입력이다.

중요한 점은 `AddMovementInput()`이 호출된 순간 Actor Transform이 즉시 변경되는 것이 아니라는 것이다.

Epic 문서상 `APawn::AddMovementInput()`은 Movement Input을 추가하고, 기본 `APawn`은 이 입력을 자동으로 이동에 적용하지 않는다. 반면 `ACharacter`와 `ADefaultPawn` 같은 파생 클래스는 자신의 Movement Component를 통해 이 입력을 처리한다.

## Pending Movement Input Vector

여러 번 들어온 이동 입력은 Movement Update에서 사용하기 위한 Input Vector로 누적될 수 있다.

```text
W 입력
→ Forward Vector 추가

D 입력
→ Right Vector 추가

결과
→ 대각선 방향의 Pending Input
```

현재 누적된 입력은 다음 API와 연결된다.

```cpp
GetPendingMovementInputVector();
```

Movement Update에서는 다음과 같이 Input Vector를 소비한다.

```cpp
ConsumeMovementInputVector();
```

Epic 문서에서 `ConsumeMovementInputVector()`는 Pending Input Vector를 반환한 뒤 0으로 Reset한다고 설명한다.

즉 매 프레임 입력이 무한히 누적되는 구조가 아니라:

```text
입력 수집
    ↓
Movement Update에서 소비
    ↓
Pending Input Reset
    ↓
다음 입력 수집
```

의 흐름이다.

> 참고  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/APawn/ConsumeMovementInputVector

## CharacterMovementComponent가 입력을 Acceleration과 Velocity로 해석한다

`ACharacter`에는 `UCharacterMovementComponent`가 기본 이동 시스템으로 포함되어 있다.

Epic 문서에서 Character Movement는 현재 `Velocity`와 `Acceleration`의 영향을 주로 받으며, `Acceleration`은 누적된 Input Vector를 기반으로 매 프레임 갱신된다고 설명한다.

개념적으로:

```text
Pending Input Vector
        ↓
Acceleration
        ↓
Velocity
        ↓
실제 이동
```

하지만 여기에도 여러 설정이 영향을 준다.

```text
MaxAcceleration
MaxWalkSpeed
GroundFriction
BrakingDeceleration
AirControl
GravityScale
MovementMode
```

따라서:

```text
Input 1.0
→ 무조건 MaxWalkSpeed로 즉시 이동
```

하는 구조가 아니다.

가속 시간이 존재할 수도 있고, 마찰과 감속이 적용될 수도 있으며, Falling 상태에서는 Walking 상태와 다른 규칙이 적용된다.

## MaxWalkSpeed의 정확한 역할

```cpp
GetCharacterMovement()->MaxWalkSpeed = 600.0f;
```

`MaxWalkSpeed`는 Walking 계열 이동에서 사용할 수 있는 최대 이동 속도를 제한하는 대표 Property다.

Sprint를 구현할 때:

```cpp
void AMyCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AMyCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
```

처럼 사용할 수 있다.

하지만:

```text
현재 Velocity = MaxWalkSpeed
```

가 항상 성립하는 것은 아니다.

Acceleration, Friction, Braking, 입력 크기, Movement Mode 등에 따라 현재 Velocity가 MaxWalkSpeed보다 낮을 수 있다.

따라서 `MaxWalkSpeed`는 **현재 프레임 이동량 자체가 아니라 Movement Simulation의 속도 제한값 중 하나**로 이해하는 것이 정확하다.

## DeltaTime은 어디에서 사용되는가

`MoveForward()`에서 직접:

```cpp
Value * MaxWalkSpeed * DeltaTime
```

을 계산하지 않아도 CharacterMovement가 프레임 시간에 따라 Movement Simulation을 수행한다.

예를 들어 내부 Velocity 계산 API인 `CalcVelocity()`도 다음 요소를 함께 받거나 사용한다.

```text
DeltaTime
Friction
Acceleration
BrakingDeceleration
현재 상태
```

따라서 개발자가 `AddMovementInput()`의 ScaleValue에 `DeltaTime`을 다시 곱해 전달하면 의도하지 않은 입력 크기가 될 수 있다.

```cpp
// 일반적인 Character 이동 입력에서는 이렇게 직접 DeltaTime을 곱할 필요가 없다.
AddMovementInput(Direction, InputValue);
```

`DeltaTime`은 CharacterMovement 내부 Simulation 단계에서 처리된다.

## ControlRotation을 이동 방향으로 바꾸기

3인칭 게임에서는 Character Actor의 Forward보다 **Controller/Camera가 보는 Yaw 방향**을 기준으로 이동시키는 경우가 많다.

```cpp
void AMyCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value))
    {
        return;
    }

    const FRotator ControlRotation =
        Controller->GetControlRotation();

    const FRotator YawRotation(
        0.0f,
        ControlRotation.Yaw,
        0.0f
    );

    const FVector ForwardDirection =
        FRotationMatrix(YawRotation)
        .GetUnitAxis(EAxis::X);

    AddMovementInput(ForwardDirection, Value);
}
```

Pitch를 제거하는 이유는 지상 이동에서 카메라가 위를 바라본다고 해서 이동 방향까지 위쪽으로 기울어지는 것을 원하지 않기 때문이다.

좌우 이동은 Y축 방향을 사용할 수 있다.

```cpp
const FVector RightDirection =
    FRotationMatrix(YawRotation)
    .GetUnitAxis(EAxis::Y);
```

## Movement Mode에 따라 같은 입력도 다르게 처리된다

CharacterMovement는 여러 Movement Mode를 지원한다.

```text
MOVE_Walking
MOVE_Falling
MOVE_Swimming
MOVE_Flying
MOVE_Custom
```

같은 Input Vector라도 현재 Movement Mode에 따라:

```text
중력 적용 여부
지면 마찰
공중 제어량
최대 속도
Collision 처리
```

가 달라진다.

따라서 Character 이동을 이해할 때:

```text
"입력이 무엇인가?"
```

만 보는 것이 아니라:

```text
"현재 CharacterMovement가 어떤 Movement Mode인가?"
```

를 함께 확인해야 한다.

## Collision까지 처리된 뒤 실제 위치가 결정된다

CharacterMovement는 계산한 Velocity만으로 Actor 위치를 무조건 변경하지 않는다.

실제 World에서는:

```text
벽
바닥
경사
계단
다른 Collision Object
```

가 존재한다.

따라서 이동 Simulation은 Collision 결과에 따라 실제 이동 거리와 방향을 조정한다.

개념적으로 전체 파이프라인은:

```text
Input Action / Axis
        ↓
Move Handler
        ↓
AddMovementInput(Direction, Scale)
        ↓
Pending Input Vector
        ↓
CharacterMovement Tick
        ↓
Acceleration 계산
        ↓
Velocity 계산
        ↓
Movement Mode별 Physics
        ↓
Collision / Floor 검사
        ↓
Character Transform 갱신
```

이다.

## 멀티플레이와의 연결


`MaxWalkSpeed`를 한 머신에서 바꾼다고 다른 머신에 그 변경이 자동 적용되지는 않는다. Sprint는 서버의 상태 결정과 소유 클라이언트 예측을 맞추는 입력·상태 전달 정책이 필요하다.
`UCharacterMovementComponent`는 Character 이동에 대한 Network Prediction과 Server Correction 구조도 기본적으로 제공한다.

따라서 멀티플레이 Character 이동을 구현할 때 단순히:

```text
Client가 Transform을 직접 Server에 전송
```

하는 구조로 새로 만들기보다 CharacterMovement의 기본 Network Movement 구조를 이해하는 것이 먼저다.

이 내용은 이동 Input의 다음 단계인 **Networked Character Movement**로 연결된다.

> 참고  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/understanding-networked-movement-in-the-character-movement-component-for-unreal-engine

## 정리

- `AddMovementInput()`은 Actor 위치를 즉시 변경하는 함수가 아니라 이동 의도를 Input Vector로 추가하는 함수다.
- Input Vector는 Movement Update에서 소비되며 `CharacterMovementComponent`가 이를 Acceleration과 Velocity 계산에 사용한다.
- 실제 이동은 `입력 × MaxWalkSpeed × DeltaTime` 하나의 공식으로 결정되지 않는다.
- `MaxWalkSpeed`는 현재 위치 변화량이 아니라 Character Movement Simulation의 속도 제한값 중 하나다.

## 관련 개념

- [Character Input System](Character%20Input%20System.md)
- PlayerController / ControlRotation
- Vector
- MaxWalkSpeed
- MovementMode
- [Collision](../../../08/TIL/2026-08-10/Unreal%20Collision%20System.md)
- DeltaTime

## 추가로 확인할 내용

- `GetPendingMovementInputVector()`를 로그로 출력해 W / D 동시 입력 시 Vector 변화 확인
- `Acceleration`, `Velocity`, `MaxWalkSpeed`를 동시에 출력해 가속 과정 확인
- Walking / Falling 상태에서 동일 입력에 대한 Movement 차이 확인
