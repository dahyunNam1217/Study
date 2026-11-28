# Unreal Animation & Collision

캐릭터 이동과 애니메이션 파라미터, 충돌 질의와 물리 전환을 9~10월 노트 중심으로 탐색합니다. 5~7월의 이동·Notify·Paper2D 실습을 함께 연결합니다. 애니메이션 파라미터와 Notify는 표현·이벤트 흐름으로, 충돌 질의와 서버 판정은 게임플레이 상태를 다루는 흐름으로 읽습니다.

## 읽는 순서

이동 컴포넌트와 AnimInstance를 읽고 상태 머신·Blend Space·Locomotion으로 진행합니다. Montage·Notify는 재생과 이벤트 처리에서, 충돌과 Ragdoll은 판정과 물리 전환에서 각각 이어서 읽을 수 있습니다.

## 이동과 포즈

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| Character Movement | 개념 정리 | 이동 컴포넌트 선택과 캐릭터 회전 설정 | [MovementComponent 종류 비교](../2026/09/TIL/2026-09-22/MovementComponent%20%EC%A2%85%EB%A5%98%20%EB%B9%84%EA%B5%90.md) · [CharacterMovement 회전 옵션](../2026/09/TIL/2026-09-26/CharacterMovement%20%ED%9A%8C%EC%A0%84%20%EC%98%B5%EC%85%98.md) |
| AnimInstance와 AnimGraph | 개념 정리 | 애니메이션 인스턴스의 갱신 시점과 포즈 계산 | [Animation Blueprint와 AnimGraph](../2026/09/TIL/2026-09-30/Animation%20Blueprint%EC%99%80%20AnimGraph.md) · [UAnimInstance 생명주기](../2026/09/TIL/2026-09-30/UAnimInstance%20%EC%83%9D%EB%AA%85%EC%A3%BC%EA%B8%B0.md) |
| 상태 전이 | 개념 정리 | 상태 그래프, 전환 규칙과 상승·낙하·착지 | [Animation State Machine](../2026/10/TIL/2026-10-01/Animation%20State%20Machine.md) · [Transition Rule](../2026/10/TIL/2026-10-01/Transition%20Rule.md) · [Jump Fall Ground 상태 전환](../2026/10/TIL/2026-10-01/Jump%20Fall%20Ground%20%EC%83%81%ED%83%9C%20%EC%A0%84%ED%99%98.md) |
| Locomotion과 혼합 | 개념 정리 | 실제 이동 속도와 Blend Space 축으로 포즈 조합 | [Locomotion과 이동 파라미터](../2026/10/TIL/2026-10-01/Locomotion%EA%B3%BC%20%EC%9D%B4%EB%8F%99%20%ED%8C%8C%EB%9D%BC%EB%AF%B8%ED%84%B0.md) · [Blend Space](../2026/10/TIL/2026-10-02/Blend%20Space.md) |

## Montage와 이벤트

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 재생과 구간 | 개념 정리 | Montage 재생 경로와 Section 전환 | [Animation Montage](../2026/10/TIL/2026-10-02/Animation%20Montage.md) · [Montage Section](../2026/10/TIL/2026-10-07/Montage%20Section.md) |
| Notify와 종료 | 개념 정리 | Notify·Notify State와 종료 콜백·Branching Point의 역할 | [AnimNotify](../2026/10/TIL/2026-10-02/AnimNotify.md) · [Montage 종료 이벤트와 Branching Point](../2026/10/TIL/2026-10-07/Montage%20%EC%A2%85%EB%A3%8C%20%EC%9D%B4%EB%B2%A4%ED%8A%B8%EC%99%80%20Branching%20Point.md) |
| Notify와 Paper2D 실습 | 직접 실습 | 월별 목차의 Notify·애니메이션 주제와 Paper2D 맵·플립북 에셋 경로 | [M04_Notify.uproject](../2026/06/M04_Notify/M04_Notify.uproject) · [M08_0_Ani.uproject](../2026/06/M08_0_Ani/M08_0_Ani.uproject) · [P01_2D.uproject](../2026/07/Platform/P01_2D/P01_2D.uproject) · [P02_2D_Topdown.uproject](../2026/07/Platform/P02_2D_Topdown/P02_2D_Topdown.uproject) · [P03_Paper2D3D.uproject](../2026/07/Platform/P03_Paper2D3D/P03_Paper2D3D.uproject) · [FlipBooks](../2026/07/Platform/P03_Paper2D3D/Content/_Study/FlipBooks/) |

## 충돌과 물리

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 채널과 응답 | 개념 정리 | Collision Enabled, Object·Trace 채널, 프로젝트 프리셋 | [Unreal Collision System](../2026/08/TIL/2026-08-10/Unreal%20Collision%20System.md) · [Collision Enabled의 모드](../2026/10/TIL/2026-10-09/Collision%20Enabled%EC%9D%98%20%EB%AA%A8%EB%93%9C.md) · [Object Channel과 Trace Channel](../2026/10/TIL/2026-10-10/Object%20Channel%EA%B3%BC%20Trace%20Channel.md) · [Custom Collision Channel과 Preset](../2026/10/TIL/2026-10-10/Custom%20Collision%20Channel%EA%B3%BC%20Preset.md) |
| 질의와 결과 | 개념 정리 | Trace·Sweep·Overlap, Single·Multi와 Hit 결과 필드 | [Line Trace와 Sweep과 Overlap](../2026/10/TIL/2026-10-09/Line%20Trace%EC%99%80%20Sweep%EA%B3%BC%20Overlap.md) · [FHitResult와 쿼리 파라미터](../2026/10/TIL/2026-10-09/FHitResult%EC%99%80%20%EC%BF%BC%EB%A6%AC%20%ED%8C%8C%EB%9D%BC%EB%AF%B8%ED%84%B0.md) · [Single Multi ByChannel ByObjectType](../2026/10/TIL/2026-10-10/Single%20Multi%20ByChannel%20ByObjectType.md) |
| 사망 연출 | 개발 사례 | Physics Asset 구성과 문서에 기록된 Ragdoll 전환·동기화 순서 | [Physics Asset과 Ragdoll](../2026/10/TIL/2026-10-08/Physics%20Asset%EA%B3%BC%20Ragdoll.md) |

## 주요 구현 사례

- **이동과 충돌 반응** · UCollidingPawnMovementComponent는 스윕 이동 결과의 Hit를 읽고, 차단 충돌에서 표면을 따라 남은 이동량을 처리합니다. 충돌 질의의 결과를 쓰는 로컬 예제입니다. [U05_Coll.uproject](../2026/05/U05_Coll/U05_Coll.uproject) · [CollidingPawnMovementComponent.cpp](../2026/05/U05_Coll/Source/U05_Coll/CollidingPawnMovementComponent.cpp) · [FHitResult와 쿼리 파라미터](../2026/10/TIL/2026-10-09/FHitResult%EC%99%80%20%EC%BF%BC%EB%A6%AC%20%ED%8C%8C%EB%9D%BC%EB%AF%B8%ED%84%B0.md)

직접 실습은 로컬 소스·설정·에셋 경로 기준입니다. Blueprint 그래프와 에디터 실행은 검증 범위 밖입니다.
개발 사례는 TIL에 기록된 관찰입니다. Don’t Melt 구현 원본은 Study에 없으며 기록된 결과는 이번 작업에서 재현하지 않았습니다.

## 관련 주제

입력과 이동은 Gameplay에서, 서버 판정과 원격 연출은 Multiplayer에서 이어서 읽을 수 있습니다.
[Unreal Gameplay](unreal-gameplay.md) · [Unreal Multiplayer](unreal-multiplayer.md) · [Study 목차](../README.md)
