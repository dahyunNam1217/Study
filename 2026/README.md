# 2026 — Unreal Engine 실습과 TIL

Blueprint 프로젝트와 멀티플레이 실습에서 출발해 Actor·입력·UI 같은 기능을 C++로 구현하며 학습했습니다. 7~10월의 날짜별 TIL에는 Unreal 개념과 함께 프로젝트 개발 중 관찰한 문제, 로그, 시행착오를 기록했습니다.

## 월별 실습

| 기간 | 학습 내용 | 자료 |
| --- | --- | --- |
| 02~03월 | Blueprint 기반의 방·캐릭터·무기·상태, 아이템 습득·AI·몹 실습 | [2월](02/README.md) · [3월](03/README.md) |
| 04월 | `NetworkStudy`, `LastManStanding` 멀티플레이 실습 | [4월](04/README.md) · [MP 프로젝트](04/MP/) |
| 05월 | C/C++ 콘솔 복습과 Actor·타이머·카메라·입력·충돌·UMG·레벨 이동 등의 기능별 실습 | [5월](05/README.md) · [타이머 소스](05/U02_Timer/Source/U02_Timer/Countdown.cpp) |
| 06월 | 이동·문·상호작용·Notify·Blueprint Interface·UI와 TPS 체력 복제 | [6월](06/README.md) · [TPS 체력 복제 소스](06/M07_TPS/Source/M07_TPS/M07_TPSCharacter.cpp) |
| 07월 | M08 멀티플레이 후속 실습, Paper2D 및 TIL | [7월](07/README.md) · [MultiPlay](07/MultiPlay/) · [Platform](07/Platform/) |
| 08~10월 | Delegate·저장·UI에서 객체·입력·카메라, 애니메이션 및 충돌로 이어지는 기술 노트 | [8월](08/README.md) · [9월](09/README.md) · [10월](10/README.md) |

`.uproject`의 `EngineAssociation` 기준으로 [LastManStanding](04/MP/LastManStanding/LastManStanding.uproject)은 **5.6**, [NetworkStudy](04/MP/NetworkStudy/NetworkStudy.uproject)를 포함한 나머지 프로젝트 41개는 **5.3**입니다.

## 날짜별 TIL

원본 수는 각 월 `TIL`의 날짜 폴더에 있는 Markdown 파일을 세며, 동일 제목 판본을 포함합니다. 대표 수는 월별 README에서 실제 원본으로 연결되는 고유 TIL 문서 수입니다.

| 월 | 학습 주제 | 원본 파일 | 대표 문서 |
| --- | --- | ---: | ---: |
| [7월](07/README.md) | C++ 기초, 서버 권한·복제·RPC, Blueprint에서 C++로, 빌드·모듈·Reflection | 53 | 51 |
| [8월](08/README.md) | Delegate·Timer, Interface, 충돌, SaveGame, UMG, Actor·Component 수명 | 29 | 27 |
| [9월](09/README.md) | 디버깅·Config, 타입·컨테이너, 객체 참조, Pawn·입력·카메라·AnimInstance | 41 | 39 |
| [10월](10/README.md) | State Machine·Montage·Notify, Ragdoll, Collision 질의 | 16 | 16 |
| 합계 | | 139 | 133 |

## 먼저 볼 문서

다음은 개념을 실제 사례와 함께 정리한 기록입니다. 네트워크 실패나 로비 상태 동기화처럼 *Don’t Melt* 개발 중 다룬 사례는 TIL에서 읽을 수 있고, 위의 월별 표에는 Study에서 직접 확인할 수 있는 실습 경로를 연결했습니다.

| 문서 | 내용 |
|---|---|
| [Network Failure Handling](07/TIL/2026-07-23/Network%20Failure%20Handling.md) | 엔진의 네트워크 실패 이벤트를 GameInstance에서 구독하고, 맵 이동 중의 정상적인 재접속과 다른 PIE 인스턴스의 실패가 "연결 끊김"으로 잘못 처리되던 문제를 걸러 낸 과정 |
| [재접속 기반 Delegate Regression Test](07/TIL/2026-07-25/재접속%20기반%20Delegate%20Regression%20Test.md) | 호스트 종료와 재접속을 반복하며 Bind·Broadcast·콜백 횟수를 따로 세어 중복 등록을 검증한 테스트 |
| [로컬 환경에서 멀티플레이 테스트하기](07/TIL/2026-07-25/로컬%20환경에서%20멀티플레이%20테스트하기%20PIE부터%20로그%20분리까지.md) | PIE 실행 구조별로 검증할 수 있는 것과 없는 것, 서버·클라이언트 로그 분리와 복제 값 비교 |
| [ServerTravel과 GameInstance Lifecycle](07/TIL/2026-07-18/ServerTravel과%20GameInstance%20Lifecycle.md) | Non-Seamless Travel에서 맵이 바뀌어도 경기 결과를 유지하는 방법 |
| [Unreal 빌드 파이프라인](07/TIL/2026-07-20/Unreal%20빌드%20파이프라인%20로그로%20실패%20단계%20판별하기.md) | UBT·UHT·Compiler·Linker 중 어디서 실패했는지 로그로 판별, 실제로 만난 C3668·C2039·C4715 |
| [Gameplay State와 UI Synchronization](08/TIL/2026-08-21/Gameplay%20State와%20UI%20Synchronization.md) | 복제 상태가 UI보다 늦게 도착할 때 기다리는 방법, 로비 인원이 `0 / ?`에서 멈춘 원인 |
| [UMG Widget: C++ 연결부터 표시까지](08/TIL/2026-08-19/UMG%20Widget%20C++%20연결부터%20표시까지.md) | C++ 빌드는 성공하고 패키징에서만 드러난 BindWidget 누락 |
| [Delegate 등록/해제 Lifecycle](08/TIL/2026-08-03/Delegate%20등록해제%20Lifecycle.md) | 구독 대상이 리스폰 등으로 바뀔 때 이전 구독을 해제하고 다시 연결하는 구조 |
| [Unreal Collision System](08/TIL/2026-08-10/Unreal%20Collision%20System.md) | 시야 판정 수정안이 오브젝트 타입 Trace의 특성 때문에 회귀를 만든다는 것을 반영 전에 발견한 사례 |
| [Line Trace와 Sweep과 Overlap](10/TIL/2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md) | Overlap으로 후보 수집 → 거리·각도 검사 → Trace로 가림 확인으로 나눈 서버 공격 판정 |
| [AnimNotify](10/TIL/2026-10-02/AnimNotify.md) · [Animation Montage](10/TIL/2026-10-02/Animation%20Montage.md) | 모든 머신에서 실행되는 Notify를 서버 판정 신호로만 쓰는 방법, 공격 Montage 예측 재생과 서버 거부 시 정지 |
| [Physics Asset과 Ragdoll](10/TIL/2026-10-08/Physics%20Asset과%20Ragdoll.md) | 사망 Ragdoll 전환 시 충돌 설정 순서와, 포즈가 아닌 "시작 사건"을 동기화하는 이유 |
| [Component 기반 책임 분리](08/TIL/2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md) | 상속과 조합의 기준, 8천 줄이 넘은 GameMode에서 리스폰 책임을 분리한 기준 |

날짜 폴더는 학습일을 나타냅니다. 개념 설명과 함께 당시의 재현 조건, 로그나 코드, 헷갈렸던 부분과 관련 문서가 있는 경우 본문에 남겨 두었습니다.
