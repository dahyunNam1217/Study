# ControlRotation과 ActorRotation

## 개념과 원리

`ControlRotation`은 Controller가 바라보거나 조준하려는 방향을 나타낸다. `ActorRotation`은 월드에 배치된 Actor 자신의 회전이다.
FPS에서는 카메라 시점과 캐릭터가 같은 방향을 바라보기도 하지만, TPS나 쿼터뷰에서는 둘을 분리하는 경우가 많다.

## 이동 방향을 계산할 때

일반적인 TPS에서는 Controller의 시점 회전 중 Yaw만 가져와 수평 이동 방향을 계산하는 경우가 있다. 카메라가 위를 보고 있다고 해서 캐릭터가 위로 걸어가도록 만드는 것은 아니기 때문이다.

`ControlRotation`을 읽는 코드와 `SetActorRotation`으로 실제 캐릭터를 회전시키는 코드를 구분하면 카메라와 몸체가 서로 다른 방향을 바라보는 이유를 이해하기 쉽다.

## 언제 사용하는가

- 마우스로 카메라를 회전시키되 캐릭터 회전을 따로 처리할 때.
- 이동 방향을 카메라 기준으로 계산할 때.
- 스프링 암의 회전이 갑자기 캐릭터에 영향을 주는지 확인할 때.

## 간단한 예시

```cpp
// 유효한 Controller로 Possess된 상태를 전제로 한 발췌
FRotator ViewRotation = Controller->GetControlRotation();
FRotator CharacterRotation = GetActorRotation();
```

## 다른 학습 내용과 연결

[SpringArm과 Camera 회전 관계](SpringArm과%20Camera%20회전%20관계.md) 및 [CharacterMovement 회전 옵션](../2026-09-26/CharacterMovement%20%ED%9A%8C%EC%A0%84%20%EC%98%B5%EC%85%98.md)과 직접 연결된다.

## 주의할 점

`GetControlRotation()`을 항상 Actor의 실제 바라보는 방향으로 간주하면 TPS 이동 및 조준 계산에서 혼동할 수 있다.
