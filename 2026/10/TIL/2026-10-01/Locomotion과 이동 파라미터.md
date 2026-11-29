# Locomotion과 이동 파라미터

## 개념과 원리

Locomotion은 캐릭터의 기본 이동 애니메이션을 관리하는 영역이다. 보통 Idle, Walk, Run 등을 속도와 이동 방향에 따라 구분한다.
`Speed`는 `Velocity.Size2D()`처럼 수평 속도를 기준으로 구할 수 있고, CharacterMovement의 `IsFalling()`으로 공중 여부를 가져올 수 있다. 가속 입력 여부와 실제 속도는 서로 다를 수 있으므로 무엇을 기준으로 동작을 바꿀지 구분한다.

## 실제 속도와 입력값

이동 키를 누른 것과 실제로 이동한 것은 다르다. 벽에 막혔다면 입력은 있지만 속도는 거의 0일 수 있다. 이런 경우 Idle/Walk 전환을 입력값 기준으로 할지 실제 속도 기준으로 할지에 따라 결과가 달라진다.

방향 값을 구할 때는 월드 속도를 그대로 사용하기보다 캐릭터의 로컬 좌표계로 변환해 전후·좌우 성분을 얻는 방법도 있다.

## 언제 사용하는가

- 멈추는 순간과 이동을 시작하는 순간의 포즈가 어색할 때.
- 제자리 회전과 실제 이동을 다른 애니메이션으로 보여주고 싶을 때.
- 걷기·뛰기·점프를 함께 구성할 때.

## 간단한 예시

```cpp
// Character와 CharacterMovement가 유효한 상황의 발췌
Speed = Character->GetVelocity().Size2D();
bIsInAir = Character->GetCharacterMovement()->IsFalling();
```

## 관련 개념

[UAnimInstance 생명주기](../../../09/TIL/2026-09-30/UAnimInstance%20%EC%83%9D%EB%AA%85%EC%A3%BC%EA%B8%B0.md), [Blend Space](../2026-10-02/Blend%20Space.md)에서 사용하는 데이터가 여기서 나온다.

## 정리하면서 확인할 점

속도가 0에 매우 가까워도 물리 계산이나 보간 때문에 작은 값이 남을 수 있다. 조건식을 `Speed == 0`으로만 구성할 필요는 없다.
