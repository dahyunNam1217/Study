# Custom Collision Channel과 Preset

## 개념과 원리

프로젝트 기본 채널만으로 구분하기 어려운 대상이 있다면 Project Settings의 Collision에서 Custom Channel을 추가할 수 있다. Collision Preset은 Object Type과 여러 채널에 대한 응답을 하나의 설정으로 묶어 재사용하는 방법이다.
같은 용도의 충돌 컴포넌트에 규칙을 반복 입력하지 않아도 된다는 장점이 있다.

## 프로젝트 전역 설정의 영향

Custom Collision Channel은 Project Settings에서 등록한 뒤 각 컴포넌트에서 어떻게 반응할지 설정해야 한다. 새 채널을 만드는 것만으로 기존 메시나 충돌 컴포넌트의 Response가 자동으로 원하는 값이 되는 것은 아니다.

동일한 정책을 여러 에셋에 적용해야 하면 Preset을 만들어 재사용할 수 있다. 프로젝트 설정 파일이 바뀌므로 Git에도 해당 설정 변경이 포함되어야 한다.

## 언제 사용하는가

- 플레이어·NPC·상호작용 물체를 다른 규칙으로 판정할 때.
- 공격용 Trace가 장식물에 막히지 않도록 충돌 응답을 설계할 때.
- 여러 컴포넌트가 같은 Collision 정책을 공유할 때.

## 관련 개념

[Object Channel과 Trace Channel](Object%20Channel과%20Trace%20Channel.md)을 먼저 이해하는 것이 좋다. 프로젝트 설정으로 정의한 채널은 `DefaultEngine.ini`와도 연결된다.

## 주의할 점

채널을 새로 만들면 기존 에셋의 기본 응답을 확인해야 한다. 코드에서 하드코딩한 채널 번호에 의존하는 설계도 피하는 편이 좋다.
