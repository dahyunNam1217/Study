# Single Multi ByChannel ByObjectType

## 공부하게 된 이유

`LineTraceSingleByChannel`, `SweepMultiByObjectType`, `OverlapMultiByObjectType`처럼 질의 함수 이름이 길고 조합이 많다. 이름을 어떻게 읽는지 정리했다.

## 이름을 읽는 법

```text
[LineTrace | Sweep | Overlap] [Test | Single | Multi] [ByChannel | ByObjectType | ByProfile]
```

| 부분 | 의미 |
|---|---|
| Test | 맞았는지 bool만 반환 |
| Single | 첫 번째 Block Hit 하나 |
| Multi | 여러 Hit |
| ByChannel | Trace 채널에 대한 대상의 Response로 판단 |
| ByObjectType | 대상의 Object Type으로 판단 |
| ByProfile | Collision Profile에 정의된 채널·응답으로 판단 |

## Multi는 모두 관통하지 않는다

ByChannel의 `Multi`는 경로상의 Overlap Hit들을 모으다가 **첫 Block Hit에서 멈춘다**. Multi로 바꿨다고 벽 뒤까지 모두 검사하지 않는다. 모든 대상을 모으려면 대상들의 응답을 Overlap으로 두거나, ByObjectType 질의를 쓴다.

## 상황별 선택

| 상황 | 선택 |
|---|---|
| 둘 사이가 막혔는지만 확인 | `LineTraceTestByChannel` |
| 바라보는 대상 하나 | `LineTraceSingleByChannel` |
| 범위 안의 Pawn 전부 | `OverlapMultiByObjectType` (`ECC_Pawn`) |

Don't Melt의 공격 판정은 범위 안 후보 수집에 `OverlapMultiByObjectType`, 가림 확인에 `LineTraceTestByChannel`을 썼다. 가림 확인은 맞은 대상이 아니라 막혔는지만 필요해서 Test를 썼다.

## 정리

- 함수 이름은 형태·결과 개수·판단 기준의 조합이다.
- ByChannel Multi는 첫 Block에서 멈춘다.
- 필요한 결과가 bool이면 Test를 쓴다.

## 관련 문서

- [Object Channel과 Trace Channel](../2026-10-10/Object%20Channel과%20Trace%20Channel.md)
- [Line Trace와 Sweep과 Overlap](../2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md)
- [FHitResult와 쿼리 파라미터](../2026-10-09/FHitResult와%20쿼리%20파라미터.md)

## 참고 자료

- [Epic Games - Traces with Raycasts](https://dev.epicgames.com/documentation/en-us/unreal-engine/traces-with-raycasts-in-unreal-engine)
