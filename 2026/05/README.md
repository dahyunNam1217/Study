# 2026-05 — Unreal Gameplay Practice

Unreal Engine의 여러 기본 Gameplay 요소를 작은 실습 단위로 구현한 기록입니다.

## Topics by Folder

| 실습 폴더 | 프로젝트 파일 | 학습 주제 | 구성 · UE |
| --- | --- | --- | --- |
| U00_Test | [U00_Test.uproject](U00_Test/U00_Test.uproject) | Actor와 Blueprint 이벤트 | C++ · 5.3 |
| U01_Start | [U01_Start.uproject](U01_Start/U01_Start.uproject) | Actor 생명주기와 이동 | C++ · 5.3 |
| U02_Timer | [U02_Timer.uproject](U02_Timer/U02_Timer.uproject) | 카운트다운과 타이머 | C++ · 5.3 |
| U03_Camera | [U03_Camera.uproject](U03_Camera/U03_Camera.uproject) | 카메라 전환 | C++ · 5.3 |
| U05_Coll | [U05_Coll.uproject](U05_Coll/U05_Coll.uproject) | Pawn 이동과 충돌 | C++ · 5.3 |
| U06_PlayerCamera | [U06_PlayerCamera.uproject](U06_PlayerCamera/U06_PlayerCamera.uproject) | Pawn 입력과 플레이어 카메라 | C++ · 5.3 |
| U07_UMG | [U07_UMG.uproject](U07_UMG/U07_UMG.uproject) | 위젯과 메뉴 | C++ · 5.3 |
| U08_FPS | [U08_FPS.uproject](U08_FPS/U08_FPS.uproject) | FPS 캐릭터 | C++ · 5.3 |
| U09_TopdownShooting | [U09_TopdownShooting.uproject](U09_TopdownShooting/U09_TopdownShooting.uproject) | 탑다운 슈팅 | C++ · 5.3 |
| U10_ClickMove | [U10_ClickMove.uproject](U10_ClickMove/U10_ClickMove.uproject) | 클릭 이동 | C++ · 5.3 |
| U11_Struct | [U11_Struct.uproject](U11_Struct/U11_Struct.uproject) | 구조체 예제 | C++ · 5.3 |
| U12_Log | [U12_Log.uproject](U12_Log/U12_Log.uproject) | 로그 | C++ · 5.3 |
| U13_OpenLV | [U13_OpenLV.uproject](U13_OpenLV/U13_OpenLV.uproject) | 레벨 이동 볼륨 | C++ · 5.3 |
| U14_Shooting | [U14_Shooting.uproject](U14_Shooting/U14_Shooting.uproject) | 슈팅 기초 | C++ · 5.3 |
| U15_Shooting_v2 | [U14_Shooting.uproject](U15_Shooting_v2/U14_Shooting.uproject) | 슈팅 후속 실습 | C++ · 5.3 |

### Portfolio View

이 시기의 핵심은 개별 기능의 완성도보다 **Timer / Camera / Collision / UI / 입력·이동 / Shooting 등 Unreal Gameplay 구성 요소를 직접 C++ 코드와 연결한 경험**입니다.

프로젝트 구성은 .uproject의 게임 모듈 선언을 기준으로 구분합니다. 학습 주제는 기존 목차와 실습 구분을 따릅니다.

- C/C++ 복습 · [00_ConsoleApplication](00_ConsoleApplication/)
- U15_Shooting_v2는 [U14_Shooting.uproject](U15_Shooting_v2/U14_Shooting.uproject)를 열며, 소스 모듈은 U14_Shooting입니다.
- 함께 읽기 · [Unreal Timer System](../08/TIL/2026-08-04/Unreal%20Timer%20System.md)

관련 월 · [4월](../04/README.md) · [6월](../06/README.md)
