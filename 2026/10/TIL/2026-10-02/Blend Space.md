# Blend Space

## 공부하게 된 이유

[Locomotion과 이동 파라미터](../2026-10-01/Locomotion과%20이동%20파라미터.md)에서 속도 값을 만든 뒤, 그 값으로 Idle·Walk·Run을 끊김 없이 이어 주는 방법을 정리했다.

## 개념과 원리

Blend Space는 입력값을 축으로 여러 애니메이션을 배치하고, 현재 값에 가까운 샘플들을 가중치로 섞는 에셋이다.

| 종류 | 축 | 예 |
|---|---|---|
| 1D | 값 하나 | `Speed`로 Idle → Walk → Run |
| 2D | 값 두 개 | 전후·좌우 속도로 8방향 이동 |

보통 Locomotion State 안에 Blend Space를 하나 넣는다. State Machine은 큰 상태를 끊어서 바꾸고, Blend Space는 한 상태 안에서 연속적으로 바뀌는 값을 처리한다.

## 축 범위가 실제 값과 맞아야 한다

축 최대값을 600으로 두었는데 캐릭터 최고 속도가 450이면 Run 샘플의 가중치가 끝까지 올라가지 않는다. 축 범위는 캐릭터 이동 속도와 함께 관리해야 하고, 이동 속도를 바꿀 때마다 Blend Space도 고쳐야 한다. Don't Melt에서 속도를 0~1로 정규화한 것도 이 결합을 끊기 위해서였다.

애니메이션의 발 이동 속도와 실제 이동 속도가 다르면 발이 미끄러져 보인다. 이것은 축 범위와는 별개로 샘플 배치나 재생 속도로 맞춘다.

## 정리

- Blend Space는 입력값에 따라 샘플을 가중치로 섞는다.
- 축 범위는 실제 값의 범위와 맞춘다. 정규화하면 이동 속도 변경에 영향을 받지 않는다.

## 관련 문서

- [Animation State Machine](../2026-10-01/Animation%20State%20Machine.md)

## 참고 자료

- [Epic Games - Blend Spaces](https://dev.epicgames.com/documentation/en-us/unreal-engine/blend-spaces-in-unreal-engine)
