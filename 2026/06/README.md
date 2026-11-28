# 2026-06 — Gameplay Interaction & UI

이동, 상호작용, Animation, UI 등 실제 Gameplay 흐름을 구성하는 실습 기록입니다.

## Topics by Folder

| 실습 폴더 | 프로젝트 파일 | 학습 주제 | 구성 · UE |
| --- | --- | --- | --- |
| M01_Run | [M01_Run.uproject](M01_Run/M01_Run.uproject) | 이동 | Blueprint 중심 · 5.3 |
| M02_Door | [M02_Door.uproject](M02_Door/M02_Door.uproject) | 문 상호작용 | Blueprint 중심 · 5.3 |
| M03_DoorRay | [M03_DoorRay.uproject](M03_DoorRay/M03_DoorRay.uproject) | Ray 기반 문 상호작용 | Blueprint 중심 · 5.3 |
| M04_Notify | [M04_Notify.uproject](M04_Notify/M04_Notify.uproject) | Animation Notify | Blueprint 중심 · 5.3 |
| M05_BP_IP | [M05_BP_IP.uproject](M05_BP_IP/M05_BP_IP.uproject) | Blueprint Interface | Blueprint 중심 · 5.3 |
| M06_BP_Chat | [M06_BP_Chat.uproject](M06_BP_Chat/M06_BP_Chat.uproject) | Blueprint 채팅 주제 | Blueprint 중심 · 5.3 |
| M07_TPS | [M07_TPS.uproject](M07_TPS/M07_TPS.uproject) | TPS 체력 복제와 투사체 | C++ · 5.3 |
| M08_0_Ani | [M08_0_Ani.uproject](M08_0_Ani/M08_0_Ani.uproject) | 애니메이션 | Blueprint 중심 · 5.3 |
| M08_1_Score | [M08_1_Score.uproject](M08_1_Score/M08_1_Score.uproject) | 점수 | Blueprint 중심 · 5.3 |
| M08_2_UI_HP | [M08_2_UI_HP.uproject](M08_2_UI_HP/M08_2_UI_HP.uproject) | 체력 UI | Blueprint 중심 · 5.3 |

### Main Connections

- 이동과 Character 제어
- Door / Ray 기반 상호작용
- Animation Notify
- Blueprint Interface
- UI / HP / Score
- TPS 흐름

이후 TIL에서는 이 기능들을 Blueprint 사용법 수준에서 끝내지 않고 **C++ 책임 분리와 객체 관계** 관점으로 다시 정리합니다.

프로젝트 구성은 .uproject의 게임 모듈 선언을 기준으로 구분합니다. 학습 주제는 기존 목차와 실습 구분을 따릅니다.

### M08 실습 순서

폴더 번호를 기준으로 M08_0_Ani → M08_1_Score → M08_2_UI_HP 다음에 [7월 MultiPlay 목차의 M08_3~M08_6](../07/README.md)가 이어집니다.

함께 읽기 · [Replication 기본 구조](../07/TIL/2026-07-14/Replication%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)

관련 월 · [5월](../05/README.md) · [7월](../07/README.md)
