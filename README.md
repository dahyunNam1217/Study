# Study

C 기초에서 C++ 객체지향과 STL을 거쳐 Unreal Engine의 Blueprint·C++ 실습으로 이어지는 학습 기록입니다. 콘솔 예제와 Unreal 프로젝트를 월별로 보관하고, 기술 개념과 문제 해결 과정은 날짜별 TIL에 기록했습니다.

## 기술 스택

- **C/C++ · STL** — C 문법 중심 예제는 `.cpp`로 작성했습니다. C++ 실습은 클래스, 객체 수명, 템플릿과 표준 컨테이너를 다룹니다.
- **Unreal Engine · Blueprint · C++** — 프로젝트 파일 기준 41개는 **5.3**, [LastManStanding](2026/04/MP/LastManStanding/LastManStanding.uproject)은 **5.6**을 지정합니다.
- **Visual Studio** — 콘솔 실습의 `.sln`·`.vcxproj`와 Unreal C++ 실습의 솔루션 및 모듈 빌드 규칙이 포함됩니다.

## 주제별 학습 자료

| 주제 | 자료 |
| --- | --- |
| [C/C++ Fundamentals](topics/cpp-foundations.md) | [C 기초](2025/08/README.md), [C++ 객체지향](2025/10/README.md), [STL](2025/12/README.md) |
| [Unreal Gameplay](topics/unreal-gameplay.md) | [Actor·타이머·카메라·입력·UMG 실습](2026/05/README.md), [상호작용·UI 실습](2026/06/README.md) |
| [Unreal Multiplayer](topics/unreal-multiplayer.md) | [멀티플레이 실습](2026/04/README.md), [7월 멀티플레이 프로젝트](2026/07/MultiPlay/), [RPC 기록](2026/07/TIL/2026-07-14/RPC%20Server%20Client%20NetMulticast.md) |
| [Unreal Animation & Collision](topics/unreal-animation-collision.md) | [10월 애니메이션·충돌 노트](2026/10/README.md), [Paper2D·플립북 실습](2026/07/Platform/P03_Paper2D3D/) |

## 연도별 학습 과정

- [2025년 — C/C++ 및 STL](2025/README.md) · 콘솔 입출력과 메모리 관리에서 객체지향, 표준 라이브러리, 자료구조로 진행합니다.
- [2026년 — Unreal 실습 및 TIL](2026/README.md) · Blueprint와 멀티플레이 실습에서 기능별 C++ 예제와 날짜별 기술 기록으로 이어집니다.

## 대표 사례

- **공룡 달리기 콘솔 실습** · 실시간 입력, 콘솔 좌표 출력, 장애물 충돌과 점수를 게임 루프에서 연결했습니다. [Study18 소스](2025/08/C/C/Study18%28%EA%B3%B5%EB%A3%A1%EB%8B%AC%EB%A6%AC%EA%B8%B0%29.cpp)
- **TPS 체력 복제** · `M07_TPS`의 캐릭터는 `CurrentHealth`를 복제하고 `OnRep_CurrentHealth`에서 후속 갱신을 호출합니다. [M07_TPSCharacter.cpp](2026/06/M07_TPS/Source/M07_TPS/M07_TPSCharacter.cpp) · [Replication 기본 구조](2026/07/TIL/2026-07-14/Replication%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- **재접속 시 Delegate 점검** · 호스트 종료와 재접속을 반복하면서 등록·브로드캐스트·콜백 횟수를 비교한 개발 기록입니다. [재접속 기반 Delegate Regression Test](2026/07/TIL/2026-07-25/%EC%9E%AC%EC%A0%91%EC%86%8D%20%EA%B8%B0%EB%B0%98%20Delegate%20Regression%20Test.md)

## 저장소 구조

```text
Study/
├── README.md
├── topics/               주제별 학습 인덱스
├── 2025/                 C/C++ 콘솔 실습과 STL
│   └── 08/ ~ 12/
└── 2026/                 Unreal 프로젝트와 학습 기록
    ├── 02/ ~ 06/         Blueprint, 멀티플레이, C++ 기능별 실습
    ├── 07/               MultiPlay, Platform, TIL
    └── 08/ ~ 10/         날짜별 Unreal TIL
```

작성 순서대로 읽으려면 연도별 README에서 월을 고르고, 2026년 기술 노트는 해당 월의 `TIL/YYYY-MM-DD/`에서 찾을 수 있습니다. 특정 기술부터 보려면 위의 **주제별 학습 자료**에서 실습이나 문서를 선택하면 됩니다.
