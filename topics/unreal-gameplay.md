# Unreal Gameplay

2~3월 Blueprint 실습과 5~6월 C++ 실습을 객체 구조, 입력, 이벤트, UI와 데이터 관리 노트와 함께 읽는 경로입니다.

## 읽는 순서

프로젝트·모듈과 객체 계층을 먼저 읽고, Reflection·생명주기·Component를 확인합니다. 이후 입력, 타이머, 상호작용, UI 중 필요한 실습으로 이동합니다. 저장과 데이터 에셋은 별도 갈래입니다.

## 프로젝트와 객체

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 프로젝트와 모듈 | 개념 정리 | Config·Content·Source의 역할과 Build.cs 의존성 | [Unreal 프로젝트 파일 구조](../2026/09/TIL/2026-09-09/Unreal%20%ED%94%84%EB%A1%9C%EC%A0%9D%ED%8A%B8%20%ED%8C%8C%EC%9D%BC%20%EA%B5%AC%EC%A1%B0.md) · [Unreal Module System](../2026/07/TIL/2026-07-20/Unreal%20Module%20System.md) · [Unreal Module의 Public Private Source 구조와 Build.cs Dependency](../2026/07/TIL/2026-07-20/Unreal%20Module%EC%9D%98%20Public%20Private%20Source%20%EA%B5%AC%EC%A1%B0%EC%99%80%20Build.cs%20Dependency.md) |
| 객체 계층과 Framework | 개념 정리 | UObject·AActor·APawn·ACharacter 계층과 GameMode·Controller의 역할 | [Unreal 객체 계층과 UObject](../2026/07/TIL/2026-07-24/Unreal%20%EA%B0%9D%EC%B2%B4%20%EA%B3%84%EC%B8%B5%EA%B3%BC%20UObject.md) · [Unreal Gameplay Framework](../2026/07/TIL/2026-07-24/Unreal%20Gameplay%20Framework.md) · [GameMode와 Default Class 설정](../2026/07/TIL/2026-07-24/GameMode%EC%99%80%20Default%20Class%20%EC%84%A4%EC%A0%95.md) |
| 생명주기 | 개념 정리 | 생성자, 배치·스폰, BeginPlay의 책임 | [Actor Lifecycle](../2026/08/TIL/2026-08-24/Actor%20Lifecycle.md) · [Constructor Construction BeginPlay 차이](../2026/08/TIL/2026-08-26/Constructor%20Construction%20BeginPlay%20%EC%B0%A8%EC%9D%B4.md) |
| Reflection | 개념 정리 | UHT가 등록하는 타입·프로퍼티·함수 정보 | [Unreal Reflection System](../2026/07/TIL/2026-07-27/Unreal%20Reflection%20System.md) · [UPROPERTY와 Property System](../2026/07/TIL/2026-07-27/UPROPERTY%EC%99%80%20Property%20System.md) · [UFUNCTION과 함수 Reflection](../2026/07/TIL/2026-07-28/UFUNCTION%EA%B3%BC%20%ED%95%A8%EC%88%98%20Reflection.md) |
| Component 설계 | 개념 정리 | Actor와 컴포넌트의 소유 관계, Native 생성과 책임 분리 | [ActorComponent와 Component Architecture](../2026/08/TIL/2026-08-26/ActorComponent%EC%99%80%20Component%20Architecture.md) · [CreateDefaultSubobject와 Native Component](../2026/08/TIL/2026-08-28/CreateDefaultSubobject%EC%99%80%20Native%20Component.md) · [Component 기반 책임 분리 Composition over Inheritance](../2026/08/TIL/2026-08-31/Component%20%EA%B8%B0%EB%B0%98%20%EC%B1%85%EC%9E%84%20%EB%B6%84%EB%A6%AC%20Composition%20over%20Inheritance.md) |

## 입력, 상호작용, UI

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 입력과 이동 | 개념 정리 | Enhanced Input 매핑, 입력 벡터 소비, Possession | [Character Input System](../2026/07/TIL/2026-07-29/Character%20Input%20System.md) · [입력을 실제 이동으로 AddMovementInput과 CharacterMovementComponent](../2026/07/TIL/2026-07-29/%EC%9E%85%EB%A0%A5%EC%9D%84%20%EC%8B%A4%EC%A0%9C%20%EC%9D%B4%EB%8F%99%EC%9C%BC%EB%A1%9C%20AddMovementInput%EA%B3%BC%20CharacterMovementComponent.md) · [Possess UnPossess OnPossess](../2026/09/TIL/2026-09-23/Possess%20UnPossess%20OnPossess.md) |
| 타이머와 이벤트 | 개념 정리 | 반복 타이머, Delegate 시그니처와 구독 해제 시점 | [Unreal Timer System](../2026/08/TIL/2026-08-04/Unreal%20Timer%20System.md) · [Delegate Signature와 Callback](../2026/08/TIL/2026-08-03/Delegate%20Signature%EC%99%80%20Callback.md) · [Delegate 등록해제 Lifecycle](../2026/08/TIL/2026-08-03/Delegate%20%EB%93%B1%EB%A1%9D%ED%95%B4%EC%A0%9C%20Lifecycle.md) |
| Interaction | 개념 정리 | Interface 호출과 오버랩 Delegate의 역할 | [Unreal_Interface_필요성부터_실전_설계까지](../2026/08/TIL/2026-08-07/Unreal_Interface_%ED%95%84%EC%9A%94%EC%84%B1%EB%B6%80%ED%84%B0_%EC%8B%A4%EC%A0%84_%EC%84%A4%EA%B3%84%EA%B9%8C%EC%A7%80.md) · [OnComponentBeginOverlap과 Overlap Delegate](../2026/08/TIL/2026-08-10/OnComponentBeginOverlap%EA%B3%BC%20Overlap%20Delegate.md) |
| 초기 Blueprint 실습 | 직접 실습 | 객체·아이템·AI 학습 분류와 프로젝트 설정·에셋 위치 확인 | [02 목차](../2026/02/README.md) · [03 목차](../2026/03/README.md) · [Study03_Room.uproject](../2026/02/03_Room/Study03_Room.uproject) · [Study09_ItemPickup.uproject](../2026/03/09_ItemPickUp/Study09_ItemPickup.uproject) |
| 문과 Ray 상호작용 | 직접 실습 | 6월 목차와 프로젝트 설정에서 확인한 상호작용 실습 | [M02_Door.uproject](../2026/06/M02_Door/M02_Door.uproject) · [M03_DoorRay.uproject](../2026/06/M03_DoorRay/M03_DoorRay.uproject) |
| UMG 바인딩 | 개발 사례 | C++ 위젯과 Widget Blueprint 연결 및 BindWidget 확인 과정 | [UMG Widget C++ 연결부터 표시까지](../2026/08/TIL/2026-08-19/UMG%20Widget%20C%2B%2B%20%EC%97%B0%EA%B2%B0%EB%B6%80%ED%84%B0%20%ED%91%9C%EC%8B%9C%EA%B9%8C%EC%A7%80.md) |
| 데이터 관리 | 개념 정리 | 데이터 에셋·테이블과 저장 슬롯의 역할 | [UDataAsset](../2026/09/TIL/2026-09-19/UDataAsset.md) · [UDataTable과 FTableRowBase](../2026/09/TIL/2026-09-19/UDataTable%EA%B3%BC%20FTableRowBase.md) · [Unreal SaveGame 시스템 구조](../2026/08/TIL/2026-08-14/Unreal%20SaveGame%20%EC%8B%9C%EC%8A%A4%ED%85%9C%20%EA%B5%AC%EC%A1%B0.md) · [SaveGame 실전 - 생성, 로드, 동기·비동기 저장](../2026/08/TIL/2026-08-17/SaveGame%20%EC%8B%A4%EC%A0%84%20-%20%EC%83%9D%EC%84%B1%2C%20%EB%A1%9C%EB%93%9C%2C%20%EB%8F%99%EA%B8%B0%C2%B7%EB%B9%84%EB%8F%99%EA%B8%B0%20%EC%A0%80%EC%9E%A5.md) |

## 주요 구현 사례

- **Actor 생명주기** · AFloatingActor는 BeginPlay와 Tick을 오버라이드하며 Tick에서 위치와 회전을 갱신합니다. Actor 생명주기 노트와 함께 봅니다. [U01_Start.uproject](../2026/05/U01_Start/U01_Start.uproject) · [FloatingActor.cpp](../2026/05/U01_Start/Source/U01_Start/FloatingActor.cpp) · [Actor Lifecycle](../2026/08/TIL/2026-08-24/Actor%20Lifecycle.md)
- **타이머** · ACountdown::BeginPlay에서 반복 타이머를 등록하고 AdvencedTimer에서 시간을 갱신합니다. 종료 조건에 도달하면 타이머를 해제합니다. [U02_Timer.uproject](../2026/05/U02_Timer/U02_Timer.uproject) · [Countdown.cpp](../2026/05/U02_Timer/Source/U02_Timer/Countdown.cpp) · [Unreal Timer System](../2026/08/TIL/2026-08-04/Unreal%20Timer%20System.md)
- **Pawn 이동** · UCollidingPawnMovementComponent::TickComponent가 SafeMoveUpdatedComponent로 이동을 시도하고 충돌 시 SlideAlongSurface를 호출합니다. [CollidingPawnMovementComponent.cpp](../2026/05/U05_Coll/Source/U05_Coll/CollidingPawnMovementComponent.cpp) · [MovementComponent 종류 비교](../2026/09/TIL/2026-09-22/MovementComponent%20%EC%A2%85%EB%A5%98%20%EB%B9%84%EA%B5%90.md)
- **로컬 메뉴** · AUMGGameModeBase::ChangeMenuWidget에서 현재 위젯을 제거하고 새 위젯을 생성해 뷰포트에 추가합니다. [U07_UMG.uproject](../2026/05/U07_UMG/U07_UMG.uproject) · [UMGGameModeBase.cpp](../2026/05/U07_UMG/Source/U07_UMG/UMGGameModeBase.cpp) · [UMG Widget C++ 연결부터 표시까지](../2026/08/TIL/2026-08-19/UMG%20Widget%20C%2B%2B%20%EC%97%B0%EA%B2%B0%EB%B6%80%ED%84%B0%20%ED%91%9C%EC%8B%9C%EA%B9%8C%EC%A7%80.md)
- **레벨 이동** · ALevelTransferVolume::NotifyActorBeginOverlap에서 조건을 검사한 뒤 지정한 레벨을 OpenLevel로 엽니다. [U13_OpenLV.uproject](../2026/05/U13_OpenLV/U13_OpenLV.uproject) · [LevelTransferVolume.cpp](../2026/05/U13_OpenLV/Source/U13_OpenLV/LevelTransferVolume.cpp) · [OnComponentBeginOverlap과 Overlap Delegate](../2026/08/TIL/2026-08-10/OnComponentBeginOverlap%EA%B3%BC%20Overlap%20Delegate.md)

직접 실습은 로컬 소스·설정·에셋 경로 기준입니다. Blueprint 그래프와 에디터 실행은 검증 범위 밖입니다.
개발 사례는 TIL에 기록된 관찰입니다. Don’t Melt 구현 원본은 Study에 없으며 기록된 결과는 이번 작업에서 재현하지 않았습니다.

## 관련 주제

클래스·메모리 기초에서 객체 수명으로, 상태 소유권에서 복제로, 입력·이동에서 애니메이션으로 이어집니다.
[C/C++ Fundamentals](cpp-foundations.md) · [Unreal Multiplayer](unreal-multiplayer.md) · [Unreal Animation & Collision](unreal-animation-collision.md) · [Study 목차](../README.md)
