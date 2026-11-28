# 8월: Delegate, Interface, Collision, SaveGame, UMG, Component

7월에 만든 구조 위에서 객체끼리 연결하는 방법(Delegate, Interface, Timer)과 Actor·Component의 생명주기를 정리했다.

✅ 표시는 Don't Melt 프로젝트에 적용한 내용이 함께 정리된 문서다.

## Delegate와 Timer

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-03 | [Delegate Signature와 Callback](TIL/2026-08-03/Delegate%20Signature와%20Callback.md) | 시그니처 선언과 Callback 형태 |
| 08-03 | [AddDynamic과 Dynamic Delegate](TIL/2026-08-03/AddDynamic과%20Dynamic%20Delegate.md) | Dynamic Delegate와 UFUNCTION 요구 조건 |
| 08-03 | [Delegate 등록/해제 Lifecycle](TIL/2026-08-03/Delegate%20등록해제%20Lifecycle.md) ✅ | 구독자와 이벤트 소스의 수명이 다를 때의 해제 전략 |
| 08-04 | [AddUObject와 FDelegateHandle](TIL/2026-08-04/AddUObject와%20FDelegateHandle.md) | Native Delegate 등록과 Handle로 해제 |
| 08-04 | [Unreal Timer System: FTimerManager / FTimerHandle / FTimerDelegate / One-shot / Repeating](TIL/2026-08-04/Unreal%20Timer%20System.md) | FTimerManager, One-shot·Repeating Timer |
| 08-04 | [Blueprint Delay → C++ Timer](TIL/2026-08-04/Blueprint%20Delay%20to%20C++%20Timer.md) | Delay 노드를 Timer로 옮기기 |
| 08-04 | [Timer Helper와 공통 Delay Utility](TIL/2026-08-04/Timer%20Helper%EC%99%80%20%EA%B3%B5%ED%86%B5%20Delay%20Utility.md) | 반복되는 타이머 등록을 공통 함수로 묶는 기준 |

## Interface와 Actor 탐색

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-07 | [Unreal Interface: 필요성부터 실전 설계까지](TIL/2026-08-07/Unreal_Interface_%ED%95%84%EC%9A%94%EC%84%B1%EB%B6%80%ED%84%B0_%EC%8B%A4%EC%A0%84_%EC%84%A4%EA%B3%84%EA%B9%8C%EC%A7%80.md) | Cast 분기를 Interface로 바꾸는 기준과 설계 |
| 08-05 | [Interface 기반 Actor 탐색](TIL/2026-08-05/Interface%20기반%20Actor%20탐색.md) | `GetAllActorsWithInterface`의 실제 비용과 대안 |
| 08-12 | [Cast<>를 통한 Actor 타입 검사](TIL/2026-08-12/Cast를%20통한%20Actor%20타입%20검사.md) | Cast를 쓸 때와 다른 방법을 쓸 때 |
| 08-12 | [GetAllActorsOfClass](TIL/2026-08-12/GetAllActorsOfClass.md) | World 전체 검색의 비용 |
| 08-12 | [nullptr / IsValid / Guard Clause](TIL/2026-08-12/IsValid,%20nullptr,%20Guard%20Clause.md) | nullptr과 IsValid가 답하는 질문의 차이, Guard Clause |

## Collision

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-10 | [Unreal Collision System](TIL/2026-08-10/Unreal%20Collision%20System.md) ✅ | Object Type·Response·Preset, 오브젝트 타입 Trace 회귀 사례 |
| 08-10 | [OnComponentBeginOverlap과 Overlap Delegate](TIL/2026-08-10/OnComponentBeginOverlap과%20Overlap%20Delegate.md) | Overlap Delegate 바인딩 흐름 |

## SaveGame

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-14 | [Unreal SaveGame 시스템 구조](TIL/2026-08-14/Unreal%20SaveGame%20시스템%20구조.md) | USaveGame과 슬롯 구조 |
| 08-17 | [SaveGame 실전: 생성, 로드, 동기·비동기 저장](TIL/2026-08-17/SaveGame%20실전%20-%20생성,%20로드,%20동기·비동기%20저장.md) | 저장·로드와 동기·비동기 선택 |
| 08-18 | [GUID 기반 Level-Placed Actor 고유 ID와 Collectible 상태 저장](TIL/2026-08-18/GUID%20기반%20Level-Placed%20Actor%20고유%20ID와%20Collectible%20상태%20저장.md) | 배치된 Actor를 FGuid로 식별해 획득 상태 저장 |

## UI

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-19 | [UMG Widget: C++ 연결부터 표시까지](TIL/2026-08-19/UMG%20Widget%20C++%20연결부터%20표시까지.md) ✅ | BindWidget, 위젯 생성 위치, Cook에서만 드러난 바인딩 누락 |
| 08-21 | [Gameplay State와 UI Synchronization](TIL/2026-08-21/Gameplay%20State와%20UI%20Synchronization.md) ✅ | UI가 늦게 도착하는 복제 상태를 기다리는 방법, 로비 인원 `0 / ?` 문제 |

## Actor와 Component

| 날짜 | 문서 | 내용 |
|---|---|---|
| 08-24 | [Actor Lifecycle](TIL/2026-08-24/Actor%20Lifecycle.md) ✅ | 배치·Spawn 경로별 생명주기, `SpawnActorDeferred` |
| 08-26 | [Constructor / Construction / BeginPlay 차이](TIL/2026-08-26/Constructor%20Construction%20BeginPlay%20차이.md) | 세 초기화 지점이 보장하는 것 |
| 08-26 | [ActorComponent와 Component Architecture](TIL/2026-08-26/ActorComponent와%20Component%20Architecture.md) ✅ | Ownership·Registration·Attachment 구분 |
| 08-28 | [CreateDefaultSubobject와 Native Component](TIL/2026-08-28/CreateDefaultSubobject와%20Native%20Component.md) | 생성자에서 Component 만들기 |
| 08-28 | [UPROPERTY 선언과 실제 Component 생성의 차이](TIL/2026-08-28/UPROPERTY%20선언과%20실제%20Component%20생성의%20차이.md) | 선언과 생성은 별개 |
| 08-28 | [FindComponentByClass를 통한 Component 탐색](TIL/2026-08-28/FindComponentByClass를%20통한%20Component%20탐색.md) | Component 탐색 시점과 캐싱 |
| 08-31 | [Component 기반 책임 분리: Composition over Inheritance](TIL/2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md) ✅ | 상속과 조합의 기준, GameMode 분리에 적용 |
| 08-31 | [C++ Component와 Blueprint Component 중복](TIL/2026-08-31/C++%20Component와%20Blueprint%20Component%20중복.md) | C++로 옮길 때 Component가 두 개 남는 문제 |

[← 전체 학습 기록](../README.md)

원본 29개 · 대표 27개. 같은 제목의 별도 판본 2개가 원본 수에 포함됩니다.

관련 월 · [7월](../07/README.md) · [9월](../09/README.md)
