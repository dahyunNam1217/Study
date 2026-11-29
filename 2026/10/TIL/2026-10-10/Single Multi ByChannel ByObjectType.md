# Single Multi ByChannel ByObjectType

## 공부하게 된 이유

`LineTraceSingleByChannel`, `SweepMultiByObjectType`, `OverlapMultiByObjectType`처럼 질의 함수 이름이 길고 조합이 많다. 이름을 어떻게 읽는지 정리했다.

## 이름을 읽는 법

```text
[LineTrace | Sweep | Overlap] [Test | Single | Multi] [ByChannel | ByObjectType | ByProfile]
```

| 부분 | 의미 |
|---|---|
| Test | 함수가 정의한 조건을 만족하는지 bool로 반환. 예를 들어 `LineTraceTestByChannel`은 차단 여부를 검사 |
| Single | 한 결과를 반환. `LineTraceSingleByChannel`은 가장 가까운 차단 Hit를 반환 |
| Multi | 결과를 배열로 반환. 어떤 Hit를 포함하는지와 반환 bool의 의미는 함수별로 확인 |
| ByChannel | Trace 채널에 대한 대상의 Response로 판단 |
| ByObjectType | 대상의 Object Type으로 판단 |
| ByProfile | Collision Profile에 정의된 채널·응답으로 판단 |

## Multi는 모두 관통하지 않는다

`LineTraceMultiByChannel`과 `SweepMultiByChannel`은 경로를 검사해 첫 Blocking Hit가 있으면 그 지점까지만 결과에 포함한다. 이 규칙을 이름에 `Multi`가 붙은 모든 함수에 적용할 수는 없다.

`OverlapMultiByChannel`과 `OverlapMultiByObjectType`은 지정 위치에 둔 형상과 겹치는 대상을 조사한다. 시작점에서 끝점까지 이동하는 경로가 없으므로 첫 차단 지점에서 멈추는 질의가 아니다. 범위 안의 Pawn 후보를 모을 때는 `OverlapMultiByObjectType`에 Pawn Object Type을 지정한다. Line Trace나 Sweep에서 Object Type으로 필터링할 때도 결과와 종료 조건은 해당 API를 확인한다.

## 상황별 선택

| 상황 | 선택 |
|---|---|
| 둘 사이가 막혔는지만 확인 | `LineTraceTestByChannel` |
| 바라보는 대상 하나 | `LineTraceSingleByChannel` |
| 범위 안의 Pawn 전부 | `OverlapMultiByObjectType` (`ECC_Pawn`) |

Don't Melt의 공격 판정은 범위 안 후보 수집에 `OverlapMultiByObjectType`, 가림 확인에 `LineTraceTestByChannel`을 썼다. 가림 확인은 맞은 대상이 아니라 막혔는지만 필요해서 Test를 썼다.

## 정리

- 함수 이름은 형태·결과 개수·판단 기준의 조합이다.
- `LineTraceMultiByChannel`과 `SweepMultiByChannel`은 첫 Blocking Hit까지 검사한다. Overlap은 지정 위치에서 형상과 겹치는 대상을 조사한다.
- 필요한 결과가 bool이면 Test를 쓴다.

## 관련 문서

- [Object Channel과 Trace Channel](../2026-10-10/Object%20Channel과%20Trace%20Channel.md)
- [Line Trace와 Sweep과 Overlap](../2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md)
- [FHitResult와 쿼리 파라미터](../2026-10-09/FHitResult와%20쿼리%20파라미터.md)

## 참고 자료

- [Epic Games - Traces with Raycasts](https://dev.epicgames.com/documentation/en-us/unreal-engine/traces-with-raycasts-in-unreal-engine)
