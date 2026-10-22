# Pawn 입력과 PlayerController 입력

## 개념과 원리

PlayerController와 Pawn은 모두 입력 처리에 관여할 수 있지만 책임을 구분하면 관리가 편하다. PlayerController는 플레이어의 의도·카메라·UI 입력 모드 등을 관리하기 좋고, Pawn은 실제 이동이나 행동처럼 자신의 기능에 가까운 코드를 두기 좋다.
Enhanced Input에서는 `Input Mapping Context`의 활성 상태와 입력을 바인딩한 로컬 객체를 함께 확인해야 한다.

## 역할을 나눠 생각하기

PlayerController는 플레이어의 입력을 받아 처리하고 제어 대상을 Possess한다. Pawn은 실제 월드의 조작 대상이며 이동·공격 동작을 수행하는 주체가 될 수 있다.

입력 바인딩 위치는 프로젝트 구조에 따라 달라질 수 있다. 메뉴 조작처럼 Pawn이 바뀌어도 유지할 기능인지, 현재 Pawn에 종속되는 행동인지를 먼저 구분하면 코드를 배치하기 쉽다.

## 언제 사용하는가

- 캐릭터를 바꿔 타도 공통 입력을 유지하고 싶을 때.
- 게임플레이 입력과 메뉴 조작을 구분할 때.
- 입력 로그는 찍히지만 Pawn이 움직이지 않는 문제를 분석할 때.

## 함께 보면 좋은 내용

[Possess UnPossess OnPossess](Possess%20UnPossess%20OnPossess.md)와 연결된다. 기존 TIL의 `Character Input System`, `Enhanced Input` 내용에서 역할 분리를 더 세분화한 주제다.

## 주의할 점

입력 함수가 어느 클래스에 있든 실제로 로컬 플레이어의 Input Component와 Mapping Context가 올바르게 설정돼 있어야 한다.
