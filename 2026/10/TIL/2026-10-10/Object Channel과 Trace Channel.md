# Object Channel과 Trace Channel

## 개념과 원리

Object Channel은 컴포넌트가 어떤 종류의 객체인지 나타내는 데 사용된다. Trace Channel은 특정 목적의 충돌 검사를 할 때 어떤 종류의 대상을 맞힐지 응답을 설정하는 기준이다.
둘 모두 Unreal의 Collision Response 설정과 연결되지만, 질문의 기준이 다르다. 객체 종류를 묻는 질의와 특정 검사용 채널을 사용하는 질의를 구분해야 한다.

## 질문의 출발점이 다름

ByChannel 질의는 "이 Trace 채널에 Block/Overlap으로 반응하는 것은 무엇인가?"를 묻는다. ByObjectType 질의는 "이 Object Type에 해당하는 대상이 있는가?"를 묻는다.

Object Channel과 Trace Channel 모두 프로젝트에서 사용자 정의할 수 있지만, 사용하는 API와 컴포넌트 응답 규칙이 다르다.

## 언제 사용하는가

- 공격 판정이 Pawn만 맞혀야 할 때.
- 상호작용용 Trace가 벽이나 아이템 중 어느 것을 맞힐지 정할 때.
- 사용자 지정 충돌 채널을 추가할 때.

## 관련 개념

[Custom Collision Channel과 Preset](Custom%20Collision%20Channel과%20Preset.md)에서 프로젝트에 규칙을 추가하는 방식을 정리한다. [Trace 함수 유형](Single%20Multi%20ByChannel%20ByObjectType.md)의 ByChannel/ByObjectType과 이어진다.

## 헷갈리기 쉬운 점

채널을 추가한 후에도 모든 컴포넌트가 자동으로 원하는 Response를 갖는 것은 아니다. Preset과 각 컴포넌트 설정을 함께 확인한다.
