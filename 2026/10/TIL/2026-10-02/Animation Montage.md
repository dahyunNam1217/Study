# Animation Montage

## 공부하게 된 이유

Locomotion은 State Machine이 매 프레임 값으로 고르지만, 공격·피격·상호작용은 "지금 이 동작을 재생하라"는 요청으로 시작된다. 이런 일회성 동작을 다루는 Montage를 정리했다.

## 재생 경로

Montage 에셋을 만들었다고 화면에 나오지 않는다.

```text
AnimInstance::Montage_Play → Montage가 Slot에 포즈를 보냄 → AnimGraph의 Slot 노드 → 최종 포즈
```

AnimGraph에 해당 Slot 노드가 없으면 `Montage_Play`가 성공해도 아무것도 보이지 않는다. 상체만 덮어씌우려면 Slot 결과를 `Layered blend per bone`으로 하체 Locomotion과 섞는다.

## Montage는 게임플레이 상태가 아니다

공격 판정과 입력 제한은 프로젝트의 상태와 규칙으로 결정한다. Montage는 재생과 이벤트 시점을 제공하고, Root Motion을 쓰도록 설정했다면 캐릭터 이동에도 영향을 줄 수 있다.

멀티플레이에서는 이 구분이 더 중요하다. Don't Melt의 공격은 다음처럼 나눴다.

| 단계 | 담당 |
|---|---|
| 공격 가능 여부, 공격 상태 변경 | 서버의 CharacterStateComponent |
| 공격 Montage 재생 | 소유 클라이언트는 입력 즉시 예측 재생, 다른 클라이언트는 Multicast로 재생 |
| 서버가 공격을 거부함 | 소유 클라이언트가 예측 재생한 Montage를 `Montage_Stop`으로 블렌드 아웃 |
| Multicast를 놓쳤거나 늦음 | 복제된 ActionState가 Attack으로 바뀐 것을 보고 Montage가 재생 중이 아니면 시작 |

마지막 항목처럼 Montage 재생을 RPC 하나에만 맡기지 않고, 복제된 상태에서 연출을 복구할 수 있게 했다. 이미 예측 재생한 소유 클라이언트는 다시 재생하지 않는다.

## 정리

- Montage는 AnimGraph의 Slot을 거쳐야 화면에 나온다.
- Montage 재생과 게임플레이 상태 변경은 별개다.
- 멀티플레이에서는 예측 재생, 서버 거부 시 정지, 복제 상태 기반 복구까지 함께 설계한다.

## 관련 문서

- [Montage Section](../2026-10-07/Montage%20Section.md)
- [AnimNotify](../2026-10-02/AnimNotify.md)
- [Montage 종료 이벤트와 Branching Point](../2026-10-07/Montage%20종료%20이벤트와%20Branching%20Point.md)
- [RPC: Server, Client, NetMulticast](../../../07/TIL/2026-07-14/RPC%20Server%20Client%20NetMulticast.md)

## 참고 자료

- [Epic Games - Animation Montage](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-montage-in-unreal-engine)
