# Pawn 컴포넌트 구성: Capsule / SkeletalMesh / FloatingPawnMovement / SpringArm / Camera

## 공부하게 된 이유

직접 조작하는 `APawn`을 구성하면서 **충돌 / 외형 / 이동 / 카메라** 책임을 어떤 Component가 담당하는지 정리했다.

## Component 구조

```text
APawn
│
├─ CapsuleComponent (Root)
│   ├─ SkeletalMeshComponent
│   └─ SpringArmComponent
│       └─ CameraComponent
│
└─ FloatingPawnMovement
    └─ 이동 기능 담당
       (Scene Attachment 대상 아님)
```

`UFloatingPawnMovement`는 `USceneComponent`가 아니므로 `SetupAttachment()`로 Transform 계층에 붙이는 Component가 아니다.

---

## 핵심 Component

### CapsuleComponent — 충돌 / Root

```cpp
CapsuleComponent =
    CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));

RootComponent = CapsuleComponent;
```

Pawn의 기본 Transform 기준과 단순한 Collision 형태를 담당한다.

### SkeletalMeshComponent — 외형

```cpp
MeshComponent =
    CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));

MeshComponent->SetupAttachment(CapsuleComponent);
```

```text
Capsule     → Gameplay Collision
SkeletalMesh → 실제 보이는 캐릭터
```

처럼 충돌과 시각적 표현을 분리한다.

### FloatingPawnMovement — 이동

```cpp
MovementComponent =
    CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Movement"));
```

`UFloatingPawnMovement`는 간단한 Pawn 이동을 제공하는 `UPawnMovementComponent` 계열이다.

- 속도/가속도 제한 제공
- Gravity는 기본 구현하지 않음
- 자신의 `TickComponent()`에서 이동 갱신
- 일반적으로 소유 Pawn의 RootComponent를 이동

### SpringArm / Camera — 3인칭 시점

```cpp
SpringArmComponent =
    CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
SpringArmComponent->SetupAttachment(CapsuleComponent);

CameraComponent =
    CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
```

SpringArm은 자식을 일정 거리 떨어뜨리는 Camera Boom 역할을 하며, Collision Test가 활성화되어 있으면 장애물 충돌 시 Arm을 줄일 수 있다.

---

## AddMovementInput과 MovementComponent

`AddMovementInput()` 자체는 **APawn이 제공하는 함수**다.

```cpp
AddMovementInput(GetActorForwardVector(), Value);
```

따라서 `UFloatingPawnMovement`가 없어도 호출 자체는 가능하다.

다만 Base `APawn`은 추가된 Movement Input을 자동으로 실제 이동에 적용하지 않는다.

```text
AddMovementInput()
        ↓
Movement Input 축적
        ↓
Pawn 또는 MovementComponent가 소비
        ↓
실제 이동
```

`UFloatingPawnMovement` 같은 `UPawnMovementComponent`를 사용하면 이 입력을 이용한 이동 처리를 맡길 수 있다. 직접 구현하는 Pawn이라면 `ConsumeMovementInputVector()` 등을 이용해 자체 이동 로직을 작성할 수도 있다.

---

## 언제 사용하는가

| 책임 | Component |
|---|---|
| 충돌 / Root Transform | `UCapsuleComponent` |
| 캐릭터 외형 | `USkeletalMeshComponent` |
| 간단한 Pawn 이동 | `UFloatingPawnMovement` |
| Camera Boom | `USpringArmComponent` |
| 실제 View | `UCameraComponent` |

```text
Attachment Hierarchy
→ SceneComponent의 Transform 관계

MovementComponent
→ Pawn을 이동시키는 기능
```

두 구조를 같은 계층으로 보지 않는다.

## 정리

> Pawn을 구성할 때는 Component의 나열 순서보다 **각 Component의 책임과 Scene Attachment 여부**를 구분하는 것이 중요하다.

`AddMovementInput()`은 APawn이 제공하고, 실제 Movement Input을 이동으로 적용하는 책임은 Pawn 자체 또는 MovementComponent에 있다.

## 참고 자료

- Epic Games — `APawn::AddMovementInput`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/APawn/AddMovementInput
- Epic Games — `UPawnMovementComponent`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UPawnMovementComponent
- Epic Games — `UFloatingPawnMovement`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UFloatingPawnMovement
- Epic Games — `USpringArmComponent`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/USpringArmComponent
