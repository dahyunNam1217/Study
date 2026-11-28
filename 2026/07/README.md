# 7월: C++ 기초, 네트워크, Gameplay Framework, Reflection

## 실습 프로젝트

프로젝트 구성은 .uproject의 게임 모듈 선언을 기준으로 구분합니다. 학습 주제는 기존 목차와 실습 구분을 따릅니다.

### MultiPlay — 멀티플레이

| 실습 폴더 | 프로젝트 파일 | 학습 주제 | 구성 · UE |
| --- | --- | --- | --- |
| M08_3_PlayUI | [M08_3_PlayUI.uproject](MultiPlay/M08_3_PlayUI/M08_3_PlayUI.uproject) | 플레이 UI | Blueprint 중심 · 5.3 |
| M08_4_Respawn | [M08_4_Respawn.uproject](MultiPlay/M08_4_Respawn/M08_4_Respawn.uproject) | 리스폰 | Blueprint 중심 · 5.3 |
| M08_5_Etc | [M08_5_Etc.uproject](MultiPlay/M08_5_Etc/M08_5_Etc.uproject) | 추가 실습 | Blueprint 중심 · 5.3 |
| M08_6_Inven | [M08_6_Inven.uproject](MultiPlay/M08_6_Inven/M08_6_Inven.uproject) | 인벤토리 | Blueprint 중심 · 5.3 |

폴더 번호를 따라 6월의 [M08_0~M08_2 실습](../06/README.md)에서 이어서 볼 수 있습니다.

### Platform — Paper2D

| 실습 폴더 | 프로젝트 파일 | 학습 주제 | 구성 · UE |
| --- | --- | --- | --- |
| P01_2D | [P01_2D.uproject](Platform/P01_2D/P01_2D.uproject) | Paper2D 기초 | Blueprint 중심 · 5.3 |
| P02_2D_Topdown | [P02_2D_Topdown.uproject](Platform/P02_2D_Topdown/P02_2D_Topdown.uproject) | 2D 탑다운 | Blueprint 중심 · 5.3 |
| P03_Paper2D3D | [P03_Paper2D3D.uproject](Platform/P03_Paper2D3D/P03_Paper2D3D.uproject) | 3D 공간의 Paper2D | Blueprint 중심 · 5.3 |

## TIL — 날짜별 기술 기록

[7월 TIL 안내](TIL/README.md)에서 날짜별 기록을 찾거나, 아래 주제별 목차에서 문서를 고를 수 있습니다.

C++ 문법을 다시 정리하고, Blueprint로 만들던 기능을 C++로 옮기면서 Unreal의 네트워크·빌드·Reflection 구조를 공부했다.

✅ 표시는 Don't Melt 프로젝트에 적용한 내용이 함께 정리된 문서다.

## C++ 기초

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-13 | [Pointer와 Reference](TIL/2026-07-13/Pointer와%20Reference.md) | 포인터와 참조, Raw Pointer·`TObjectPtr`·`TWeakObjectPtr`·`TSoftObjectPtr` 선택 흐름 |
| 07-13 | [const와 Const Correctness](TIL/2026-07-13/const와%20Const%20Correctness.md) | const 위치에 따른 의미와 Getter에 const를 붙이는 기준 |
| 07-13 | [함수의 데이터 전달 방식](TIL/2026-07-13/함수의%20데이터%20전달%20방식.md) | 값·참조·const 참조 전달을 고르는 기준 |
| 07-13 | [함수의 선언 · 정의 · 호출](TIL/2026-07-13/함수의%20선언%20·%20정의%20·%20호출.md) | 선언과 정의의 분리, 시그니처 일치 |
| 07-13 | [Scope와 접근 제어](TIL/2026-07-13/Scope와%20접근%20제어.md) | 접근 제어와 UPROPERTY 지정자의 구분 |
| 07-13 | [배열의 구조와 인덱싱 (1차원 배열)](TIL/2026-07-13/배열의%20구조와%20인덱싱%20%281차원%20배열%29.md) | 배열 메모리 배치와 인덱스 범위 |
| 07-13 | [2차원 배열과 메모리 구조](TIL/2026-07-13/2차원%20배열과%20메모리%20구조.md) | 2차원 배열의 행 우선 배치 |
| 07-13 | [배열 탐색과 Counting](TIL/2026-07-13/배열%20탐색과%20Counting.md) | 배열 순회와 조건별 개수 세기 |
| 07-17 | [C++ 상속과 다형성](TIL/2026-07-17/C++%20상속과%20다형성.md) | virtual, override, 부모 포인터로 자식 호출 |
| 07-17 | [Lambda와 Capture](TIL/2026-07-17/Lambda와%20Capture.md) | Capture 방식별 수명 문제와 `[this]` 대신 약한 참조를 쓰는 경우 |
| 07-17 | [Move Semantics 기초 (MoveTemp)](TIL/2026-07-17/Move%20Semantics%20기초%20%28MoveTemp%29.md) | 복사와 이동, `MoveTemp` |
| 07-17 | [C++ 컴파일 오류를 읽는 방법](TIL/2026-07-17/C++%20컴파일%20오류를%20읽는%20방법.md) | 첫 오류부터 읽고 연쇄 오류를 구분하는 법 |

## 네트워크

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-14 | [Client-Server Architecture와 서버 권한](TIL/2026-07-14/Client-Server%20Architecture와%20서버%20권한.md) | HasAuthority·Ownership·Owning Connection 구분, Listen Server에서 헷갈리는 이유 |
| 07-14 | [Replication 기본 구조](TIL/2026-07-14/Replication%20기본%20구조.md) | 복제 흐름, `DOREPLIFETIME`, 서버에서는 OnRep이 자동 호출되지 않는 점 |
| 07-14 | [RPC: Server / Client / NetMulticast](TIL/2026-07-14/RPC%20Server%20Client%20NetMulticast.md) ✅ | RPC 종류와 실행 위치, Multicast가 Relevancy를 따른다는 점 |
| 07-16 | [Multiplayer Match Flow: Lobby → Ready → Countdown → Playing → Finished](TIL/2026-07-16/Multiplayer%20Match%20Flow%20Lobby%20Ready%20Countdown%20Playing%20Finished.md) ✅ | 로비→준비→카운트다운→경기→종료 흐름과 서버 종료 시각 복제 |
| 07-18 | [ServerTravel과 GameInstance Lifecycle](TIL/2026-07-18/ServerTravel과%20GameInstance%20Lifecycle.md) ✅ | Seamless·Non-Seamless Travel에서 살아남는 객체와 경기 결과 전달 |
| 07-23 | [Network Failure Handling](TIL/2026-07-23/Network%20Failure%20Handling.md) ✅ | `OnNetworkFailure` 구독 수명과, 정상 이동·다른 PIE 인스턴스의 실패를 걸러 낸 과정 |
| 07-25 | [로컬 환경에서 멀티플레이 테스트하기: PIE부터 로그 분리까지](TIL/2026-07-25/로컬%20환경에서%20멀티플레이%20테스트하기%20PIE부터%20로그%20분리까지.md) ✅ | PIE 실행 구조별로 검증할 수 있는 것과 없는 것, 로그 분리 |
| 07-25 | [재접속 기반 Delegate Regression Test](TIL/2026-07-25/재접속%20기반%20Delegate%20Regression%20Test.md) ✅ | 호스트 종료·재접속 반복 시 콜백이 정확히 한 번 오는지 검증한 테스트 |

## Blueprint → C++

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-15 | [Blueprint를 C++로 변환하는 사고방식](TIL/2026-07-15/Blueprint를%20C++로%20변환하는%20사고방식.md) | 노드를 옮기는 것이 아니라 책임을 나누는 것 |
| 07-15 | [Blueprint 실행 흐름 → C++ Control Flow](TIL/2026-07-15/Blueprint%20실행%20흐름%20to%20C++%20Control%20Flow.md) | Branch, ForEach, Cast, Set 노드를 C++ 흐름으로 다시 구성 |
| 07-15 | [Blueprint 요소별 C++ 전환: Component / Event / Interface / Construction Script](TIL/2026-07-15/Blueprint%20요소별%20C++%20전환%20Component%20Event%20Interface%20Construction%20Script%20역할%20분리.md) | Component, Event, Interface, Construction Script의 C++ 대응 |
| 07-22 | [C++ 클래스와 Blueprint 상속 구조](TIL/2026-07-22/C++%20클래스와%20Blueprint%20상속%20구조.md) | C++ 부모와 Blueprint 자식의 관계 |
| 07-22 | [C++와 Blueprint의 역할 분리](TIL/2026-07-22/C++와%20Blueprint의%20역할%20분리.md) | 규칙은 C++, 에셋·튜닝은 Blueprint |

## 모듈과 빌드

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-20 | [Unreal Engine Architecture Index](TIL/2026-07-20/Unreal%20Engine%20Architecture%20Index.md) | 빌드·모듈 문서를 질문별로 찾는 색인 |
| 07-20 | [Unreal Module System](TIL/2026-07-20/Unreal%20Module%20System.md) | 모듈 단위와 `.uproject`·`Build.cs` |
| 07-20 | [Unreal Module의 Public/Private Source 구조와 Build.cs Dependency](TIL/2026-07-20/Unreal%20Module의%20Public%20Private%20Source%20구조와%20Build.cs%20Dependency.md) | Public/Private 폴더와 의존성 선언 |
| 07-20 | [C++ Header 참조 구조: #include와 Forward Declaration](TIL/2026-07-20/C++%20Header%20참조%20구조%20include와%20Forward%20Declaration.md) | include를 줄이는 전방 선언 |
| 07-20 | [Unreal API 매크로: 모듈 간 Export / Import](TIL/2026-07-20/Unreal%20API%20매크로%20모듈%20간%20Export%20Import.md) | `MODULE_API` 매크로와 링크 오류 |
| 07-20 | [Unreal 빌드 파이프라인: 로그로 실패 단계 판별하기](TIL/2026-07-20/Unreal%20빌드%20파이프라인%20로그로%20실패%20단계%20판별하기.md) ✅ | UBT·UHT·Compiler·Linker 중 어디서 실패했는지 로그로 판별, 실제 오류 사례 |
| 07-20 | [빌드 실행 방식: Live Coding / Hot Reload / Clean Build / Incremental Build](TIL/2026-07-20/빌드%20실행%20방식%20Live%20Coding%20Hot%20Reload%20Clean%20Build%20Incremental%20Build.md) | Live Coding과 전체 빌드를 고르는 기준 |
| 07-20 | [Unreal Generated Files와 원본 파일](TIL/2026-07-20/Unreal%20Generated%20Files와%20원본%20파일.md) | 지워도 되는 생성 파일과 원본 |
| 07-20 | [DerivedDataCache와 Shader Cache](TIL/2026-07-20/DerivedDataCache와%20Shader%20Cache.md) | DDC와 셰이더 캐시의 역할 |

## Gameplay Framework

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-24 | [Unreal Gameplay Framework](TIL/2026-07-24/Unreal%20Gameplay%20Framework.md) ✅ | GameMode, GameState, PlayerState, Controller, Pawn의 책임과 존재 위치 |
| 07-24 | [GameMode와 Default Class 설정](TIL/2026-07-24/GameMode와%20Default%20Class%20설정.md) | GameMode 선택과 Default Class 결정의 두 단계 |
| 07-24 | [Unreal 객체 계층과 UObject](TIL/2026-07-24/Unreal%20객체%20계층과%20UObject.md) | UObject → Actor → Pawn → Character 계층 |
| 07-24 | [Unreal 클래스 네이밍과 타입 Prefix](TIL/2026-07-24/Unreal%20클래스%20네이밍과%20타입%20Prefix.md) | U, A, F, E, I, T 접두사 |
| 07-29 | [Character Input System](TIL/2026-07-29/Character%20Input%20System.md) ✅ | Enhanced Input과 Mapping Context 전환 |
| 07-29 | [입력을 실제 이동으로: AddMovementInput과 CharacterMovementComponent](TIL/2026-07-29/입력을%20실제%20이동으로%20AddMovementInput과%20CharacterMovementComponent.md) ✅ | 입력이 이동으로 바뀌는 경로와 달리기 속도 예측 문제 |
| 07-29 | [Unreal Damage System](TIL/2026-07-29/Unreal%20Damage%20System.md) | `ApplyDamage`·`TakeDamage` 흐름, 체력 변경 책임, 서버 판정 |

## Reflection과 UObject

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-27 | [Unreal Reflection System](TIL/2026-07-27/Unreal%20Reflection%20System.md) | UHT가 만드는 타입 정보와 그 쓰임 |
| 07-27 | [GENERATED_BODY와 .generated.h](TIL/2026-07-27/GENERATED_BODY와%20.generated.h.md) ✅ | 생성 코드 연결과 IntelliSense 오탐 |
| 07-27 | [UCLASS / USTRUCT / UENUM](TIL/2026-07-27/UCLASS%20USTRUCT%20UENUM.md) | 타입별 매크로와 지정자 |
| 07-27 | [UPROPERTY와 Property System](TIL/2026-07-27/UPROPERTY와%20Property%20System.md) | UPROPERTY가 GC·에디터·복제에 주는 의미 |
| 07-28 | [UFUNCTION과 함수 Reflection](TIL/2026-07-28/UFUNCTION과%20함수%20Reflection.md) | UFUNCTION이 필요한 경우 |
| 07-28 | [CDO와 Class Defaults](TIL/2026-07-28/CDO와%20Class%20Defaults.md) | CDO가 생성되는 시점과 기본값 |
| 07-28 | [Class Reference와 Object Reference](TIL/2026-07-28/Class%20Reference와%20Object%20Reference.md) | 클래스 참조와 인스턴스 참조 |
| 07-28 | [UObject Reference와 TObjectPtr](TIL/2026-07-28/UObject%20Reference와%20TObjectPtr.md) ✅ | 강한 참조, 약한 참조, 콜백 안의 참조 |

## Delegate 입문

| 날짜 | 문서 | 내용 |
|---|---|---|
| 07-31 | [Unreal Delegate의 기본 구조](TIL/2026-07-31/Unreal%20Delegate의%20기본%20구조.md) | Delegate 종류와 바인딩 방식 |
| 07-31 | [이벤트와 함수의 차이](TIL/2026-07-31/이벤트와%20함수의%20차이.md) | 호출하는 쪽과 받는 쪽의 결합 |

[← 전체 학습 기록](../README.md)

원본 53개 · 대표 51개. 같은 제목의 별도 판본 2개가 원본 수에 포함됩니다.
