# Unreal 디버그 출력

## 개념과 원리

언리얼에서 상태를 확인하는 방법은 로그만 있는 것이 아니다. `GEngine->AddOnScreenDebugMessage`로 화면에 문자열을 띄우거나, `DrawDebugLine`, `DrawDebugSphere` 같은 함수를 이용해 공간 정보를 시각화할 수 있다.
값의 변화를 확인하는 데는 로그가 유용하고, 위치·거리·방향처럼 공간적인 정보는 디버그 도형이 이해하기 쉽다.

## 출력 수단 선택

- 시간이 지나도 기록을 다시 확인해야 하는 값 → `UE_LOG`.
- 짧은 입력 반응과 상태 변화 → 화면 메시지.
- 위치·사거리·탐색 반경처럼 3D 공간에서 확인할 값 → `DrawDebug*`.

`DrawDebugLine`의 시작점과 끝점은 월드 좌표다. 카메라 앞을 검사하는 코드라면 시점 위치와 Forward Vector로 계산한 끝점을 전달해야 선이 의도한 위치에 나타난다.

## 언제 사용하는가

- Line Trace가 어느 방향으로 나가는지 확인할 때.
- 충돌 반경이나 탐지 범위를 화면에서 비교할 때.
- 짧은 실행 중 캐릭터의 속도·상태를 즉시 확인하고 싶을 때.

## 간단한 예시

```cpp
if (GEngine)
{
    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow,
        TEXT("입력 확인"));
}
DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.f);
```

## 관련 개념

`UE_LOG`는 기록을 남기기 좋지만, 디버그 도형은 공간적 오류를 파악할 때 더 직접적이다. [Line Trace와 Sweep과 Overlap](../../../10/TIL/2026-10-09/Line%20Trace%EC%99%80%20Sweep%EA%B3%BC%20Overlap.md)와 함께 보면 좋다.

## 헷갈리기 쉬운 점

디버그 출력은 화면 표시 시간과 개발 빌드 여부를 고려해야 한다. `GEngine` 포인터를 사용하기 전에는 유효 여부를 확인한다.
