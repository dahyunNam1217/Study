# PlayerController와 Pawn 초기화 순서

## 개념과 원리

플레이어 접속 과정에서는 Controller가 생성되고 Pawn을 생성하거나 지정한 뒤 Possess가 이어질 수 있다. 실제 이벤트 호출 순서는 게임 모드 설정, 네트워크 환경, Pawn 생성 방식에 영향을 받는다.
서버의 `BeginPlay`, `PostLogin`, `OnPossess`를 한 줄로 단순화하기보다 각 이벤트가 보장하는 조건을 나누어 이해해야 한다.

## 네트워크에서는 시점이 다를 수 있음

서버에서 Pawn이 만들어져 Possess가 끝났어도 Remote Client에서 같은 참조가 아직 준비되지 않았을 수 있다. 복제 도착 시점을 고려해 `OnRep_Pawn`·`AcknowledgePossession` 등 관련 콜백을 찾아보는 것이 도움이 된다.

초기화 흐름을 확인할 때는 서버 로그와 클라이언트 로그를 구분해서 찍고, 같은 이름의 이벤트가 어느 인스턴스에서 실행됐는지 함께 기록해야 해석하기 쉽다.

## 언제 사용하는가

- `GetPawn()`이 null인 시점에 발생하는 문제를 확인할 때.
- 서버에서는 정상인데 Remote Client에서 초기 입력이 되지 않을 때.
- 플레이어 입장 후 UI/Camera 연결 시점을 결정할 때.

## 관련 개념

[GameMode PostLogin StartPlay Logout](GameMode%20PostLogin%20StartPlay%20Logout.md), [Possess UnPossess OnPossess](../2026-09-23/Possess%20UnPossess%20OnPossess.md)와 함께 보면 흐름을 연결하기 쉽다.

## 구분할 부분

프로젝트마다 Pawn을 레벨에 미리 배치할 수도 있고 런타임에 Spawn할 수도 있다. 실행 로그 없이 하나의 고정 호출 순서를 모든 경우에 적용하지 않는다.
