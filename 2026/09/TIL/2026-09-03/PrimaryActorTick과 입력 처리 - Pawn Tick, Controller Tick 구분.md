# PrimaryActorTick과 입력 처리: Pawn Tick / Controller Tick 구분

## 공부하게 된 이유

`PrimaryActorTick.bCanEverTick`과 Player 입력을 함께 다루면서 **Pawn Actor Tick이 입력 처리의 필수 조건인지**를 구분할 필요가 있었다.

## PrimaryActorTick의 역할

Actor의 `Tick()`에 매 프레임 로직을 작성하려면 Actor Tick을 사용할 수 있게 설정해야 한다.

```cpp
AMyPawn::AMyPawn()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 매 프레임 직접 처리할 로직
}
```

Epic 문서에서는 `PrimaryActorTick`을 일반적으로 Constructor에서 구성하며, Runtime에는 `SetActorTickEnabled()`로 등록된 Actor Tick의 실행 여부를 제어할 수 있다고 설명한다.

중요한 점:

> `PrimaryActorTick`은 **이 Actor의 `Tick()` 실행 여부**와 관련된 설정이다. Pawn의 Input Callback 자체를 활성화하는 스위치가 아니다.

---

## Pawn Tick과 입력은 별개

```cpp
void AMyPawn::MoveForward(float Value)
{
    AddMovementInput(GetActorForwardVector(), Value);
}
```

이 Input Callback이 호출되기 위해 Pawn의 `Tick()`이 반드시 켜져 있어야 하는 것은 아니다.

따라서 다음처럼 이해하면 안 된다.

```text
Player Input
        ↓
Pawn Tick
        ↓
Input Callback
```

Pawn Tick은 **Pawn::Tick()에 직접 작성한 매 프레임 로직이 있을 때** 필요하다.

---

## Actor Tick과 Component Tick도 별개

`UFloatingPawnMovement`는 자신의 `TickComponent()`를 가진다.

```text
AMyPawn
├─ PrimaryActorTick
│   └─ Pawn::Tick()
│
└─ UFloatingPawnMovement
    └─ PrimaryComponentTick
        └─ TickComponent()
```

Actor Tick과 Component Tick은 별도의 Tick Function이므로 Pawn Actor Tick 하나로 모든 Component Tick을 판단하면 안 된다.

---

## PlayerController Tick

Epic API에서 `APlayerController::PlayerTick()`은 Player Input 처리와 `UpdateRotation()`에 관여한다고 설명한다.

따라서 Custom PlayerController에서 Tick 설정을 직접 변경했다면 입력 문제의 확인 대상이 될 수 있다.

다만 이를:

> "Pawn 입력에는 Pawn Tick과 Controller Tick이 둘 다 반드시 필요하다."

라고 일반화하면 안 된다.

특히 **Pawn Actor Tick은 일반적인 Input Binding의 필수 조건이 아니다.**

---

## 입력이 안 될 때 확인 순서

```text
1. 올바른 Pawn이 Possess되어 있는가?
2. Input Mapping / Input Action이 등록되어 있는가?
3. SetupPlayerInputComponent의 Binding이 정상인가?
4. Input Callback 자체가 호출되는가?
5. Callback은 호출되는데 이동만 안 되는가?
   → MovementComponent / Movement Input 소비 경로 확인
6. Custom PlayerController의 Tick을 직접 비활성화했는가?
```

Pawn Tick은 별도로:

```text
Pawn::Tick()에 직접 실행해야 하는 로직이 있는가?
```

를 기준으로 확인한다.

## 정리

- `PrimaryActorTick.bCanEverTick`은 Actor의 `Tick()` 사용 여부와 관련된다.
- Pawn Actor Tick은 일반적인 Input Callback의 필수 조건이 아니다.
- Actor와 Component는 각각 별도의 Tick Function을 가질 수 있다.
- `APlayerController::PlayerTick()`은 Player Input 처리 경로와 관계가 있으므로 Custom Controller Tick을 직접 수정했다면 확인한다.
- 입력 문제는 **Possession → Mapping → Binding → Callback → Movement 처리** 순으로 좁힌다.

## 참고 자료

- Epic Games — Actor Ticking  
  https://dev.epicgames.com/documentation/unreal-engine/actor-ticking-in-unreal-engine
- Epic Games — `AActor::Tick`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/AActor/Tick
- Epic Games — `AActor::SetActorTickEnabled`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/AActor/SetActorTickEnabled
- Epic Games — `APlayerController` (`PlayerTick`)  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/APlayerController
- Epic Games — `UFloatingPawnMovement`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UFloatingPawnMovement
