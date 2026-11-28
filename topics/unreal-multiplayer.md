# Unreal Multiplayer

4월 네트워크 프로젝트, TPS의 체력 복제 소스, 6~7월 M08 실습과 7~8월 네트워크 노트를 연결합니다.

## 읽는 순서

Authority·Ownership·Gameplay Framework → 프로퍼티 복제와 RPC → TPS 체력 복제 → 경기 상태와 UI → Travel·연결 실패·재접속 순으로 읽습니다.

## 권한과 상태

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 서버 권한과 소유권 | 개념 정리 | Authority, Ownership, Owning Connection과 Framework 객체의 역할 | [Client-Server Architecture와 서버 권한](../2026/07/TIL/2026-07-14/Client-Server%20Architecture%EC%99%80%20%EC%84%9C%EB%B2%84%20%EA%B6%8C%ED%95%9C.md) · [Unreal Gameplay Framework](../2026/07/TIL/2026-07-24/Unreal%20Gameplay%20Framework.md) · [GameMode PostLogin StartPlay Logout](../2026/09/TIL/2026-09-22/GameMode%20PostLogin%20StartPlay%20Logout.md) |
| 복제와 RepNotify | 개념 정리 | 복제 등록과 변경 알림, 서버와 클라이언트의 후속 처리 | [Replication 기본 구조](../2026/07/TIL/2026-07-14/Replication%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md) |
| RPC와 Relevancy | 개념 정리 | Server·Client·NetMulticast 실행 위치와 관련성 조건 | [RPC Server Client NetMulticast](../2026/07/TIL/2026-07-14/RPC%20Server%20Client%20NetMulticast.md) |
| 경기 상태와 UI | 개발 사례 | GameState 경기 단계, PlayerState 준비 상태, UI 초기화와 복제 도착 순서 | [Multiplayer Match Flow Lobby Ready Countdown Playing Finished](../2026/07/TIL/2026-07-16/Multiplayer%20Match%20Flow%20Lobby%20Ready%20Countdown%20Playing%20Finished.md) · [Gameplay State와 UI Synchronization](../2026/08/TIL/2026-08-21/Gameplay%20State%EC%99%80%20UI%20Synchronization.md) |

## 프로젝트와 연결 수명

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 4월 프로젝트 | 직접 실습 | 프로젝트 설정에서 NetworkStudy 5.3과 LastManStanding 5.6 확인 | [NetworkStudy.uproject](../2026/04/MP/NetworkStudy/NetworkStudy.uproject) · [LastManStanding.uproject](../2026/04/MP/LastManStanding/LastManStanding.uproject) |
| M08 연속 실습 | 직접 실습 | 애니메이션·점수·체력 UI에서 플레이 UI·리스폰·추가 실습·인벤토리 순으로 탐색 | [M08_0_Ani.uproject](../2026/06/M08_0_Ani/M08_0_Ani.uproject) · [M08_1_Score.uproject](../2026/06/M08_1_Score/M08_1_Score.uproject) · [M08_2_UI_HP.uproject](../2026/06/M08_2_UI_HP/M08_2_UI_HP.uproject) · [M08_3_PlayUI.uproject](../2026/07/MultiPlay/M08_3_PlayUI/M08_3_PlayUI.uproject) · [M08_4_Respawn.uproject](../2026/07/MultiPlay/M08_4_Respawn/M08_4_Respawn.uproject) · [M08_5_Etc.uproject](../2026/07/MultiPlay/M08_5_Etc/M08_5_Etc.uproject) · [M08_6_Inven.uproject](../2026/07/MultiPlay/M08_6_Inven/M08_6_Inven.uproject) |
| Travel과 연결 실패 | 개발 사례 | ServerTravel과 GameInstance 수명, 정상 이동과 실패 콜백 구분 | [ServerTravel과 GameInstance Lifecycle](../2026/07/TIL/2026-07-18/ServerTravel%EA%B3%BC%20GameInstance%20Lifecycle.md) · [Network Failure Handling](../2026/07/TIL/2026-07-23/Network%20Failure%20Handling.md) |
| Delegate와 재접속 | 개발 사례 | 재접속 시 등록·브로드캐스트·콜백 횟수 비교와 PIE 로그 분리 | [재접속 기반 Delegate Regression Test](../2026/07/TIL/2026-07-25/%EC%9E%AC%EC%A0%91%EC%86%8D%20%EA%B8%B0%EB%B0%98%20Delegate%20Regression%20Test.md) · [로컬 환경에서 멀티플레이 테스트하기 PIE부터 로그 분리까지](../2026/07/TIL/2026-07-25/%EB%A1%9C%EC%BB%AC%20%ED%99%98%EA%B2%BD%EC%97%90%EC%84%9C%20%EB%A9%80%ED%8B%B0%ED%94%8C%EB%A0%88%EC%9D%B4%20%ED%85%8C%EC%8A%A4%ED%8A%B8%ED%95%98%EA%B8%B0%20PIE%EB%B6%80%ED%84%B0%20%EB%A1%9C%EA%B7%B8%20%EB%B6%84%EB%A6%AC%EA%B9%8C%EC%A7%80.md) |
| 구독 관리 | 개념 정리 | FDelegateHandle로 네이티브 Delegate 구독을 해제하는 흐름 | [AddUObject와 FDelegateHandle](../2026/08/TIL/2026-08-04/AddUObject%EC%99%80%20FDelegateHandle.md) |

## 주요 구현 사례

- **TPS 체력 복제** · AM07_TPSCharacter::GetLifetimeReplicatedProps에서 DOREPLIFETIME으로 CurrentHealth를 등록합니다. OnRep_CurrentHealth와 서버 측 SetCurrentHealth는 OnHealthUpdate를 호출합니다. RepNotify 문서의 상태 전달과 후속 처리 분리를 코드로 볼 수 있습니다. [M07_TPS.uproject](../2026/06/M07_TPS/M07_TPS.uproject) · [M07_TPSCharacter.cpp](../2026/06/M07_TPS/Source/M07_TPS/M07_TPSCharacter.cpp) · [Replication 기본 구조](../2026/07/TIL/2026-07-14/Replication%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)

직접 실습은 로컬 소스·설정·에셋 경로 기준입니다. Blueprint 그래프와 에디터 실행은 검증 범위 밖입니다.
개발 사례는 TIL에 기록된 관찰입니다. Don’t Melt 구현 원본은 Study에 없으며 기록된 결과는 이번 작업에서 재현하지 않았습니다.

## 관련 주제

Framework의 상태 소유권과 애니메이션 이벤트의 판정 주체를 함께 확인할 수 있습니다.
[Unreal Gameplay](unreal-gameplay.md) · [Unreal Animation & Collision](unreal-animation-collision.md) · [Study 목차](../README.md)
