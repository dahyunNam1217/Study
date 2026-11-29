# 10월: Animation, Montage, Collision 질의

9월의 AnimInstance에 이어 State Machine과 Montage를, 8월의 Collision에 이어 코드로 하는 충돌 질의를 공부했다. 공격 판정과 사망 Ragdoll은 Don't Melt 코드를 기준으로 썼다.

✅ 표시는 Don't Melt 프로젝트에 적용한 내용이 함께 정리된 문서다.

## Locomotion

| 날짜 | 문서 | 내용 |
|---|---|---|
| 10-01 | [Animation State Machine](TIL/2026-10-01/Animation%20State%20Machine.md) | 애니메이션 상태는 게임 상태를 표시할 뿐 판정하지 않는다 |
| 10-01 | [Transition Rule](TIL/2026-10-01/Transition%20Rule.md) | 경계값 반복 전환과 진입·이탈 기준 분리 |
| 10-01 | [Locomotion과 이동 파라미터](TIL/2026-10-01/Locomotion과%20이동%20파라미터.md) ✅ | 입력이 아닌 실제 속도, 속도 정규화 |
| 10-01 | [Jump Fall Ground 상태 전환](TIL/2026-10-01/Jump%20Fall%20Ground%20상태%20전환.md) | 상승·낙하·착지 구분 |
| 10-02 | [Blend Space](TIL/2026-10-02/Blend%20Space.md) | 축 범위와 실제 속도의 결합 |

## Montage와 Notify

| 날짜 | 문서 | 내용 |
|---|---|---|
| 10-02 | [Animation Montage](TIL/2026-10-02/Animation%20Montage.md) ✅ | 예측 재생, 서버 거부 시 정지, 복제 상태 기반 연출 복구 |
| 10-02 | [AnimNotify](TIL/2026-10-02/AnimNotify.md) ✅ | 애니메이션 평가와 Notify 조건을 충족한 머신에서 로컬 호출. 서버의 공격 판정은 권한을 확인 |
| 10-07 | [Montage Section](TIL/2026-10-07/Montage%20Section.md) | Section 이동과 콤보 |
| 10-07 | [Montage 종료 이벤트와 Branching Point](TIL/2026-10-07/Montage%20종료%20이벤트와%20Branching%20Point.md) ✅ | 중단돼도 상태가 남지 않게 종료 콜백에서 정리 |

## Physics와 Collision 질의

| 날짜 | 문서 | 내용 |
|---|---|---|
| 10-08 | [Physics Asset과 Ragdoll](TIL/2026-10-08/Physics%20Asset과%20Ragdoll.md) ✅ | 사망 Ragdoll 전환 순서와 Multicast로 동기화하는 대상 |
| 10-09 | [Collision Enabled의 모드](TIL/2026-10-09/Collision%20Enabled의%20모드.md) | Query·Physics 참여 여부와 채널 응답의 구분 |
| 10-09 | [Line Trace와 Sweep과 Overlap](TIL/2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md) ✅ | Overlap → 수학 검사 → Trace로 나눈 공격 판정 |
| 10-09 | [FHitResult와 쿼리 파라미터](TIL/2026-10-09/FHitResult와%20쿼리%20파라미터.md) | 질의 파라미터와 결과 필드 |
| 10-10 | [Object Channel과 Trace Channel](TIL/2026-10-10/Object%20Channel과%20Trace%20Channel.md) ✅ | ByChannel과 ByObjectType이 묻는 것의 차이 |
| 10-10 | [Single Multi ByChannel ByObjectType](TIL/2026-10-10/Single%20Multi%20ByChannel%20ByObjectType.md) ✅ | 함수 이름 읽는 법, Multi가 Block에서 멈추는 점 |
| 10-10 | [Custom Collision Channel과 Preset](TIL/2026-10-10/Custom%20Collision%20Channel과%20Preset.md) | 채널 추가 시 직접 설정해야 하는 것 |

[← 전체 학습 기록](../README.md)

날짜별 TIL 16개.

관련 월 · [9월](../09/README.md)
