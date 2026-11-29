# CharacterMovement 회전 옵션

## 개념과 원리

`CharacterMovementComponent`의 회전 관련 옵션은 이동 입력을 받을 때 캐릭터가 어느 방향을 바라보는지 결정한다.
- `bOrientRotationToMovement`: 가속·이동 의도 방향을 향해 회전하는 방식.
- `bUseControllerDesiredRotation`: Controller가 원하는 회전 방향을 따르는 방식.
- `bUseControllerRotationYaw`: Character 자체에서 Controller의 Yaw 회전을 사용할지 결정하는 옵션.
설정 조합에 따라 서로 충돌하는 것처럼 보일 수 있으므로 회전 주체를 먼저 정해야 한다.

## 회전 옵션의 충돌을 피하기

카메라가 보는 방향과 이동 방향이 다른 TPS 캐릭터라면 `bOrientRotationToMovement`를 주로 검토한다. 입력 방향 대신 Controller가 원하는 방향으로 회전하게 만들려면 `bUseControllerDesiredRotation`을 검토할 수 있다.

캐릭터 자체의 `bUseControllerRotationYaw`까지 켜면 다른 설정과 의도가 겹칠 수 있다. 세 옵션을 동시에 활성화하기보다 원하는 회전 기준을 먼저 정하는 편이 이해하기 쉽다.

`CharacterMovementComponent`에서 두 이동 회전 옵션이 함께 켜지면 `bOrientRotationToMovement`가 `bUseControllerDesiredRotation`보다 우선한다. 이 회전 경로에서는 `RotationRate`가 회전 변화율을 정한다.

## 언제 사용하는가

- TPS에서 이동 방향으로 몸을 돌리고 싶을 때.
- FPS에서 컨트롤러 시점과 몸의 Yaw를 연동하고 싶을 때.
- 이동은 정상인데 캐릭터 방향이 이상하게 변할 때.

## 간단한 예시

```cpp
bUseControllerRotationYaw = false;
GetCharacterMovement()->bOrientRotationToMovement = true;
GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
```

## 관련 개념

[ControlRotation과 ActorRotation](../2026-09-28/ControlRotation%EA%B3%BC%20ActorRotation.md)을 이해해야 옵션의 의미가 분명해진다. `RotationRate`는 실제 회전 속도를 조절하는 값이다.

## 헷갈리기 쉬운 점

일반적으로 이동 방향 회전 옵션과 Controller Yaw 직접 적용을 동시에 켜면 의도와 다른 결과가 나올 수 있다. 어떤 옵션이 회전을 주도하는지 정하고 구성한다.
