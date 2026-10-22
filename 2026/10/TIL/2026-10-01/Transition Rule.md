# Transition Rule

## 공부하게 된 이유

[Animation State Machine](../2026-10-01/Animation%20State%20Machine.md)에서 State 사이를 Transition으로 잇는다는 것을 정리한 뒤, 전환 조건을 어떻게 잡아야 포즈가 떨리지 않는지 정리했다.

## 개념과 원리

Transition Rule은 bool을 반환하는 작은 그래프다. AnimInstance가 매 프레임 갱신한 `Speed`, `bIsFalling` 같은 값을 조합해 조건을 만든다. 조건이 참이 되면 바로 다음 포즈로 바뀌는 것이 아니라, Transition의 Blend 설정에 따라 두 포즈가 일정 시간 섞인다.

## 경계값에서 반복 전환되는 문제

Idle → Walk를 `Speed > 5`, Walk → Idle을 `Speed <= 5`로 두면 속도가 5 근처에서 흔들릴 때 두 State를 계속 오간다.

```text
Idle → Walk : Speed > 10
Walk → Idle : Speed < 3
```

진입과 이탈 기준을 다르게 두면(히스테리시스) 그 사이 구간에서는 현재 State가 유지된다. 블렌드 시간을 늘리는 것만으로는 떨림이 덜 보일 뿐 반복 전환 자체는 남는다.

## 정리

- Transition Rule은 AnimInstance의 값으로 만든 bool 조건이고, 전환 시 Blend 설정에 따라 포즈가 섞인다.
- 반대 방향 Transition에 같은 기준값을 쓰면 경계에서 반복 전환된다. 진입·이탈 기준을 분리한다.

## 관련 문서

- [Jump Fall Ground 상태 전환](../2026-10-01/Jump%20Fall%20Ground%20상태%20전환.md)
- [Locomotion과 이동 파라미터](../2026-10-01/Locomotion과%20이동%20파라미터.md)

## 참고 자료

- [Epic Games - Transition Rules](https://dev.epicgames.com/documentation/en-us/unreal-engine/transition-rules-in-unreal-engine)
