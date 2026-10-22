# Unreal Collision System

## 공부하게 된 이유

처음에는 Block, Overlap, Ignore 세 값만 알면 된다고 생각했다. 하지만 "벽에 막히는데 왜 Hit 이벤트는 안 나는가", "Overlap으로 설정했는데 왜 BeginOverlap이 안 오는가"는 Response만 봐서는 풀리지 않았다. 충돌 설정을 네 단계로 나눠서 보기로 했다.

```text
1. Collision Enabled → 2. Object Type → 3. 두 객체의 Response 조합 → 4. 이벤트 생성 조건
```

## 1. Collision Enabled

| 설정 | Query (Trace, Sweep, Overlap) | 물리 시뮬레이션 |
|---|:---:|:---:|
| `NoCollision` | X | X |
| `QueryOnly` | O | X |
| `PhysicsOnly` | X | O |
| `QueryAndPhysics` | O | O |

`QueryOnly`는 트리거와 캐릭터 충돌에서 자주 쓴다. Response가 아무리 Overlap이어도 `NoCollision`이면 Overlap을 기대할 수 없다.

## 2. Object Type

충돌 가능한 Body는 자기 종류(`WorldStatic`, `WorldDynamic`, `Pawn`, `PhysicsBody`, `Vehicle`, `Destructible`)를 가진다. 캐릭터 Capsule은 `Pawn`, 고정 벽은 `WorldStatic`, 움직이는 문은 `WorldDynamic`이다. 다른 Component는 이 Object Type마다 Response를 정한다.

## 3. Response는 양쪽을 함께 본다

| A | B | 결과 |
|---|---|---|
| Block | Block | Blocking |
| Overlap | Block | Overlap |
| Ignore | Overlap | 이벤트 없음 |

한쪽 설정만 보고 결과를 판단하지 않는다. 그리고 Ignore는 "그 채널의 Response가 Ignore"라는 뜻이지, 엔진이 두 객체에 대해 아무 계산도 하지 않는다는 뜻은 아니다.

## 4. 이벤트 생성 조건

### Overlap 이벤트

Epic 문서는 **양쪽 Component 모두 `GenerateOverlapEvents`가 true여야** `OnComponentBeginOverlap`이 온다고 명시한다. Response가 Overlap이라는 것과 BeginOverlap이 호출된다는 것은 다르다.

### Hit 이벤트

Block이라고 `OnComponentHit`이 항상 오지 않는다. 물리 시뮬레이션 충돌에서는 `Simulation Generates Hit Events`가 켜져 있어야 한다. Block은 막는 상호작용이고, Hit 이벤트는 그것을 알리는 조건까지 갖춘 경우다. 빠르게 움직이면 Block 객체에서 Overlap 이벤트가 나는 경우도 있어서, 이벤트 종류를 Response 이름만으로 추론하지 않는다.

## Object Channel과 Trace Channel

| | 예 | 쓰임 |
|---|---|---|
| Object Channel | `Pawn`, `WorldStatic`, `WorldDynamic` | 객체 자체의 종류 |
| Trace Channel | `Visibility`, `Camera`, 커스텀 | Trace·Sweep이 무엇에 막힐지 |

```cpp
GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility);
```

이 Trace는 두 객체의 상호 Block 관계가 아니라 각 객체의 **Visibility 채널 Response**를 본다. 이 차이는 이후 Don't Melt에서 실제로 문제가 됐다. 상호작용 시야 판정에서 다른 Pawn이 상자를 가리는 문제를 고치려고 오브젝트 타입 Trace로 바꾸는 1차 안을 검토했는데, 오브젝트 타입 Trace는 채널 Response를 무시해서 상자 자체가 가림막으로 잡히는 회귀가 생겼다. 반영 전에 발견해 폐기하고, 채널 Trace를 유지한 채 Pawn만 건너뛰도록 고쳤다.

## Overlap이 안 올 때 확인 순서

트리거에 캐릭터가 들어갔는데 이벤트가 오지 않는다면:

1. 트리거가 `QueryOnly`인가, 캐릭터 Capsule이 Query에 참여하는가
2. 캐릭터 Capsule의 Object Type이 `Pawn`인가
3. 트리거의 Pawn Response가 Overlap이고, 캐릭터 쪽이 Ignore가 아닌가
4. 양쪽 `GenerateOverlapEvents`가 true인가
5. `AddDynamic`이 실제로 실행됐고, 콜백 시그니처가 맞는가

이 순서를 따르면 설정을 무작정 바꾸지 않고 원인을 좁힐 수 있다.

## Collision Preset

Component마다 `SetCollisionEnabled`, `SetCollisionObjectType`, `SetCollisionResponseToChannel`을 직접 쓸 수도 있지만, Player·Interactable·Projectile·Trigger처럼 반복되는 규칙은 Preset으로 모은다. 빨라서가 아니라 **충돌 정책을 한곳에 모아 클래스마다 설정이 조금씩 달라지는 실수를 줄이기 위해서**다.

## 정리

- 충돌은 Block·Overlap·Ignore 하나로 결정되지 않는다. Collision Enabled, Object Type, 양쪽 Response, 이벤트 조건을 차례로 본다.
- Overlap Response와 BeginOverlap 이벤트는 다르다. 양쪽 `GenerateOverlapEvents`가 필요하다.
- Trace Channel 질의는 채널 Response를, Object Type 질의는 객체 종류를 본다. 둘을 섞으면 의도와 다른 대상이 잡힌다.

## 관련 문서

- [OnComponentBeginOverlap과 Overlap Delegate](OnComponentBeginOverlap과%20Overlap%20Delegate.md)
- [Object Channel과 Trace Channel](../../../10/TIL/2026-10-10/Object%20Channel과%20Trace%20Channel.md)
- [Single Multi ByChannel ByObjectType](../../../10/TIL/2026-10-10/Single%20Multi%20ByChannel%20ByObjectType.md)

## 참고 자료

- [Epic Games - Collision Response Reference](https://dev.epicgames.com/documentation/en-us/unreal-engine/collision-response-reference-in-unreal-engine)
- [Epic Games - Collision Overview](https://dev.epicgames.com/documentation/unreal-engine/collision-in-unreal-engine---overview)
- [Epic Games - On Component Hit](https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/Collision/OnComponentHit)
