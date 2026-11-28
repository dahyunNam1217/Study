# Animation Blueprint와 AnimGraph

## 개념과 원리

Animation Blueprint는 Skeletal Mesh의 애니메이션 동작을 구성하는 에셋이다. 내부의 `AnimGraph`는 여러 포즈를 만들고 혼합해서 최종 포즈를 출력한다.
일반 Blueprint가 게임 로직을 구성하는 데 주로 쓰인다면 AnimGraph는 각 프레임에 어떤 자세를 보여줄지를 계산하는 데 집중한다.

## 그래프에서 포즈가 만들어지는 흐름

일반적으로 이동 State Machine에서 기본 포즈를 만들고, 필요한 경우 Slot 노드에서 Montage 포즈를 섞어 최종 출력에 연결한다. 실제 노드 순서는 게임의 전신·상체 분리 여부 등에 따라 달라진다.

AnimGraph는 **최종 포즈를 계산하는 곳**이다. 공격 성공 여부나 아이템 지급 같은 게임 규칙을 AnimGraph 상태만으로 결정하지 않는 편이 안전하다.

## 언제 사용하는가

- Idle·Walk·Run 동작을 자연스럽게 전환할 때.
- 점프와 공중 상태의 포즈를 나누고 싶을 때.
- Montage나 Blend Space 결과를 최종 캐릭터 포즈에 반영할 때.

## 다른 학습 내용과 연결

[UAnimInstance 생명주기](UAnimInstance%20생명주기.md)는 AnimGraph가 참조할 데이터를 C++에서 만드는 방법과 연결된다. 그래프 안의 상태 전이는 [Animation State Machine](../../../10/TIL/2026-10-01/Animation%20State%20Machine.md)에서 다룬다.

## 구분할 부분

AnimGraph 내부의 노드 평가와 게임 스레드의 일반 Actor Tick을 완전히 같은 시점의 작업으로 취급하면 문제가 생길 수 있다. AnimInstance가 제공하는 데이터 접근 방식을 따른다.
