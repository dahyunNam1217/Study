# 9월: Unreal 기본 타입과 컨테이너, Pawn·Camera·Animation

엔진 기본 타입과 컨테이너를 정리하고, Pawn을 직접 구성하면서 입력·카메라·회전·애니메이션의 연결을 공부했다.

✅ 표시는 Don't Melt 프로젝트에 적용한 내용이 함께 정리된 문서다.

## 프로젝트와 디버깅

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-07 | [UE_LOG와 로그 카테고리](TIL/2026-09-07/UE_LOG와%20로그%20카테고리.md) | 로그 카테고리와 Verbosity |
| 09-07 | [Unreal 디버그 출력](TIL/2026-09-07/Unreal%20디버그%20출력.md) | 화면 메시지와 디버그 도형 |
| 09-07 | [Unreal Config와 ini 설정](TIL/2026-09-07/Unreal%20Config와%20ini%20설정.md) | ini 계층과 Config 변수 |
| 09-09 | [Unreal 프로젝트 파일 구조](TIL/2026-09-09/Unreal%20프로젝트%20파일%20구조.md) | 프로젝트 폴더별 역할 |
| 09-09 | [Unreal 자동 생성 폴더](TIL/2026-09-09/Unreal%20자동%20생성%20폴더.md) | 지워도 되는 폴더와 주의할 폴더 |
| 09-11 | [가변 인자 매크로와 VA_ARGS](TIL/2026-09-11/가변%20인자%20매크로와%20VA_ARGS.md) | 로그 래핑 매크로 |

## 타입과 컨테이너

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-11 | [TArray 동적 배열](TIL/2026-09-11/TArray%20동적%20배열.md) | TArray의 주요 API와 비용 |
| 09-11 | [Add와 Emplace 차이](TIL/2026-09-11/Add와%20Emplace%20차이.md) | 복사와 제자리 생성 |
| 09-11 | [컨테이너 선택과 복잡도](TIL/2026-09-11/컨테이너%20선택과%20복잡도.md) | TArray, TSet, TMap 선택 기준 |
| 09-14 | [TSet 집합 컨테이너](TIL/2026-09-14/TSet%20집합%20컨테이너.md) | 중복 없는 집합 |
| 09-14 | [TMap 키 값 컨테이너](TIL/2026-09-14/TMap%20키%20값%20컨테이너.md) | 키 조회와 결과 처리 |
| 09-11 | [FVector FRotator FTransform](TIL/2026-09-11/FVector%20FRotator%20FTransform.md) | 위치·회전·변환 타입 |
| 09-14 | [World Space와 Local Space](TIL/2026-09-14/World%20Space와%20Local%20Space.md) | 좌표계 변환 방향 |
| 09-15 | [FQuat와 Quaternion](TIL/2026-09-15/FQuat와%20Quaternion.md) | Rotator 대신 Quaternion을 쓰는 경우 |
| 09-15 | [FString FName FText 비교](TIL/2026-09-15/FString%20FName%20FText%20비교.md) | 세 문자열 타입의 용도 |
| 09-15 | [FText와 Localization](TIL/2026-09-15/FText와%20Localization.md) | 표시 문자열과 현지화 |
| 09-15 | [TCHAR와 TEXT 매크로](TIL/2026-09-15/TCHAR와%20TEXT%20매크로.md) | TCHAR와 문자열 리터럴 |

## 타입 정보와 객체 생성

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-16 | [C++ Template과 static_assert](TIL/2026-09-16/C++%20Template과%20static_assert.md) | 템플릿과 컴파일 시점 제약 |
| 09-16 | [Cast와 런타임 타입 검사](TIL/2026-09-16/Cast와%20런타임%20타입%20검사.md) | Cast의 동작과 실패 처리 |
| 09-16 | [StaticClass GetClass IsA](TIL/2026-09-16/StaticClass%20GetClass%20IsA.md) | 클래스 정보를 묻는 세 함수 |
| 09-18 | [NewObject와 SpawnActor](TIL/2026-09-18/NewObject와%20SpawnActor.md) | UObject와 Actor 생성 경로 |
| 09-18 | [TSubclassOf와 TSoftClassPtr](TIL/2026-09-18/TSubclassOf와%20TSoftClassPtr.md) | 클래스 참조와 로딩 시점 |
| 09-19 | [UDataAsset](TIL/2026-09-19/UDataAsset.md) | 데이터를 에셋으로 분리 |
| 09-19 | [UDataTable과 FTableRowBase](TIL/2026-09-19/UDataTable과%20FTableRowBase.md) | 표 형태 데이터 |
| 09-21 | [Hard Reference와 Soft Reference](TIL/2026-09-21/Hard%20Reference와%20Soft%20Reference.md) | 참조 방식과 로딩 시점 |
| 09-21 | [ConstructorHelpers FObjectFinder](TIL/2026-09-21/ConstructorHelpers%20FObjectFinder.md) | 생성자에서 에셋 경로로 찾기 |

## Pawn, Controller, 입력

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-01 | [Pawn 컴포넌트 구성: Capsule / SkeletalMesh / FloatingPawnMovement / SpringArm / Camera](TIL/2026-09-01/Pawn%20컴포넌트%20구성%20-%20Capsule,%20SkeletalMesh,%20FloatingPawnMovement,%20SpringArm,%20Camera.md) | Pawn을 직접 구성할 때 Component별 책임 |
| 09-03 | [PrimaryActorTick과 입력 처리: Pawn Tick / Controller Tick 구분](TIL/2026-09-03/PrimaryActorTick과%20입력%20처리%20-%20Pawn%20Tick,%20Controller%20Tick%20구분.md) | Tick 설정과 입력 처리는 별개 |
| 09-22 | [GameMode PostLogin StartPlay Logout](TIL/2026-09-22/GameMode%20PostLogin%20StartPlay%20Logout.md) | 접속 처리 함수와 넣지 말아야 할 가정 |
| 09-22 | [PlayerController와 Pawn 초기화 순서](TIL/2026-09-22/PlayerController와%20Pawn%20초기화%20순서.md) | Controller와 Pawn이 준비되는 순서 |
| 09-22 | [MovementComponent 종류 비교](TIL/2026-09-22/MovementComponent%20종류%20비교.md) | MovementComponent 종류별 기능과 복제 범위 |
| 09-23 | [Possess UnPossess OnPossess](TIL/2026-09-23/Possess%20UnPossess%20OnPossess.md) | 빙의 흐름과 서버 권한 |
| 09-23 | [Pawn 입력과 PlayerController 입력](TIL/2026-09-23/Pawn%20입력과%20PlayerController%20입력.md) | 입력을 어디에 둘지 |

## 카메라와 회전

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-26 | [CharacterMovement 회전 옵션](TIL/2026-09-26/CharacterMovement%20회전%20옵션.md) | `bOrientRotationToMovement`와 `bUseControllerRotationYaw` 충돌 |
| 09-26 | [FPS TPS Quarter View](TIL/2026-09-26/FPS%20TPS%20Quarter%20View.md) | 시점별 카메라·회전 설정 |
| 09-28 | [ControlRotation과 ActorRotation](TIL/2026-09-28/ControlRotation과%20ActorRotation.md) | 조준 방향과 몸 방향 |
| 09-28 | [SpringArm과 Camera 회전 관계](TIL/2026-09-28/SpringArm과%20Camera%20회전%20관계.md) | `bUsePawnControlRotation` 위치 |

## Animation

| 날짜 | 문서 | 내용 |
|---|---|---|
| 09-30 | [Animation Blueprint와 AnimGraph](TIL/2026-09-30/Animation%20Blueprint와%20AnimGraph.md) | EventGraph와 AnimGraph의 역할 |
| 09-30 | [UAnimInstance 생명주기](TIL/2026-09-30/UAnimInstance%20생명주기.md) | `NativeInitializeAnimation`과 `NativeUpdateAnimation` |

[← 전체 학습 기록](../README.md)

원본 41개 · 대표 39개. 같은 제목의 별도 판본 2개가 원본 수에 포함됩니다.

관련 월 · [8월](../08/README.md) · [10월](../10/README.md)
