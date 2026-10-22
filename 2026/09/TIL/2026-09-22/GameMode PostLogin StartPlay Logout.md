# GameMode PostLogin StartPlay Logout

## 개념과 원리

`GameMode`는 서버에서 매치 규칙과 플레이어 진입·퇴장 처리를 맡는다. `StartPlay()`는 플레이 시작 흐름에서 호출되고, `PostLogin(APlayerController*)`은 새 플레이어 로그인이 완료되었을 때, `Logout(AController*)`은 플레이어가 떠날 때 관련 처리를 수행할 수 있는 지점이다.
이 이벤트들은 모두 같은 순간에 호출되는 것이 아니므로 초기화할 데이터가 무엇인지에 따라 위치를 구분해야 한다.

## 접속 처리에 넣지 말아야 할 가정

`PostLogin`은 서버 GameMode에서 새로운 PlayerController가 로그인 완료된 뒤 호출되는 이벤트다. 그 시점에 Client 쪽 HUD가 만들어졌거나 Possess가 끝났다고 가정하지 않는다.

`Logout`에서는 PlayerController가 떠날 때 서버에서 유지하던 플레이어 관련 등록 정보를 정리할 수 있다. 클라이언트가 봐야 하는 남은 인원·매치 상태는 GameState나 PlayerState 쪽 데이터와 연결하는 편이 맞다.

## 언제 사용하는가

- 로비 입장 후 플레이어 등록 처리.
- 플레이어 접속·퇴장에 따른 서버 데이터 갱신.
- 게임 시작 시 서버의 매치 초기화 순서를 정리할 때.

## 주의할 점

`PostLogin` 이후에도 Pawn 생성·Possess 등 초기화 흐름이 이어질 수 있다. 이 이벤트 하나에 모든 클라이언트 초기화가 끝났다고 가정하지 않는다.
