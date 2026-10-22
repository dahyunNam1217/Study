# Animation State Machine

## 공부하게 된 이유

[Animation Blueprint와 AnimGraph](../../../09/TIL/2026-09-30/Animation%20Blueprint와%20AnimGraph.md)에서 AnimGraph가 최종 포즈를 만든다는 것을 정리했다. Idle, 이동, 점프처럼 포즈가 여러 개가 되면 이를 어떻게 나누고 전환할지가 필요해서 State Machine을 정리했다.

## 개념과 원리

State Machine은 AnimGraph 안에서 애니메이션 상태와 그 사이의 전환을 관리한다.

| 요소 | 역할 |
|---|---|
| State | 그 상태에서 출력할 포즈. 단일 시퀀스나 [Blend Space](../2026-10-02/Blend%20Space.md)를 넣는다 |
| Transition | 다음 State로 넘어가는 조건과 블렌드 시간 |
| Conduit | 여러 State가 공유하는 분기 지점 |

## 애니메이션 상태는 게임 상태가 아니다

State Machine의 `Jump` 상태에 있다고 캐릭터가 실제로 점프한 것이 아니다. 점프 가능 여부, 공격 중 입력 차단, 사망 여부는 Character나 Component의 게임플레이 상태가 판단하고, State Machine은 그 값을 읽어 **보여주기만** 한다. 애니메이션 상태를 판정 기준으로 쓰면 서버와 클라이언트의 애니메이션 진행이 다를 때 결과도 달라진다.

그래서 Transition 조건도 애니메이션 상태 이름이 아니라 속도, 공중 여부 같은 실제 값으로 만든다.

## 정리

- State는 포즈를, Transition은 전환 조건과 블렌드를 정한다.
- State Machine은 게임플레이 상태를 표시할 뿐 판정하지 않는다.

## 관련 문서

- [Transition Rule](../2026-10-01/Transition%20Rule.md)
- [Locomotion과 이동 파라미터](../2026-10-01/Locomotion과%20이동%20파라미터.md)
- [UAnimInstance 생명주기](../../../09/TIL/2026-09-30/UAnimInstance%20생명주기.md)

## 참고 자료

- [Epic Games - State Machines](https://dev.epicgames.com/documentation/en-us/unreal-engine/state-machines-in-unreal-engine)
