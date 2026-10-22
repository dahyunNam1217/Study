# Unreal C++ 학습 기록 (2026.07 – 2026.10)

멀티플레이 게임 **Don't Melt**를 Unreal Engine 5 C++로 만들면서 공부한 내용을 정리한 TIL이다. 개념 정리에서 끝내지 않고, 프로젝트에서 실제로 부딪힌 문제와 그때 확인한 로그·코드를 해당 개념 문서에 함께 남겼다.

- 기간: 2026년 7월 13일 – 10월 10일
- 문서: 132개 (7월 51, 8월 26, 9월 39, 10월 16)
- 중심 주제: 서버 권한 기반 멀티플레이, Delegate와 객체 수명, Actor·Component 구조, 애니메이션과 충돌 판정

## 먼저 볼 문서

프로젝트에서 직접 문제를 겪고 원인을 좁혀 해결한 기록이 들어 있는 문서다.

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

## 월별 기록

| 월 | 주제 | 문서 수 |
|---|---|---|
| [7월](07/README.md) | C++ 기초, Replication·RPC, ServerTravel, 네트워크 실패 처리, Blueprint → C++, 모듈과 빌드, Gameplay Framework, Reflection | 51 |
| [8월](08/README.md) | Delegate와 Timer, Interface, Collision, SaveGame, UMG와 상태 동기화, Actor·Component 생명주기 | 26 |
| [9월](09/README.md) | 로그·Config, Unreal 타입과 컨테이너, 객체 생성과 참조, Pawn·Controller·입력, 카메라와 회전, AnimInstance | 39 |
| [10월](10/README.md) | State Machine, Montage와 Notify, Ragdoll, Collision 질의 | 16 |

학습 순서는 대체로 다음과 같이 이어진다.

```text
7월  C++ 기초 → 네트워크(서버 권한, 복제, RPC) → Blueprint를 C++로 → 빌드 구조 → Gameplay Framework → Reflection
8월  Delegate·Timer → Interface → Collision → SaveGame → UMG·상태 동기화 → Actor·Component 생명주기
9월  디버깅 도구 → 타입·컨테이너 → 객체 생성과 참조 → Pawn·입력 → 카메라·회전 → AnimInstance
10월 State Machine → Montage·Notify → Ragdoll → Collision 질의
```

## 문서 구성

문서는 대체로 같은 순서로 작성했다. 짧은 개념 정리는 일부 항목을 생략했다.

1. **공부하게 된 이유**: 어떤 문제나 의문에서 시작했는지
2. 본문: 개념, 동작 방식, 코드 예시
3. **주의할 점**: 헷갈렸던 부분
4. **정리**: 핵심만 다시
5. **관련 문서**, **참고 자료**: 이어서 볼 TIL과 Epic Games 공식 문서

Unreal의 클래스·함수·개념 이름(Replication, Authority, Delegate 등)은 공식 문서와 같은 영어 표기를 그대로 썼다.

## 폴더 구조

```text
Study/
├─ README.md          ← 이 문서
├─ 07/
│  ├─ README.md       ← 7월 문서 목록
│  └─ TIL/
│     ├─ 2026-07-13/
│     └─ ...
├─ 08/
├─ 09/
└─ 10/
```

날짜 폴더는 공부한 날짜이고, 같은 날 공부한 주제는 한 폴더에 들어 있다.
