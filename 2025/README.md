# 2025 — C / C++ Foundations

게임 개발에 필요한 프로그래밍 기반을 **C → C++ → STL** 순서로 학습한 기록입니다.

## Learning Timeline

| 기간 | 주제 | 핵심 내용 | 기록 |
|---|---|---|---|
| 2025.08.11 ~ 2025.09.09 | C 기초 | 자료형, 연산자, 조건/반복, 배열, 함수, 포인터, 구조체 | [08](./08/) |
| 2025.09.13 ~ 2025.10.03 | C 추가 개념 | 파일 입출력, 변수 수명, 헤더/소스 분리, 전처리기, 매크로 | [09](./09/) |
| 2025.10.08 ~ 2025.11.19 | C++ / OOP | 클래스, 생성자/소멸자, 상속, 가상 함수, 다형성, 템플릿 | [10](./10/) |
| 2025.11.20 ~ 2025.12.18 | C++ 추가 개념 | `std::string`, 변환, binding, delegate, file stream | [11](./11/) |
| 2025.12.27 ~ 2026.01.24 | STL | vector, deque, list, set, map, stack 등 | [12](./12/) |

## Why This Matters for Unreal C++

2025 기록은 독립적인 문법 암기용이 아니라 이후 Unreal Engine 학습의 기반입니다.

- 포인터 / 참조 → UObject·Actor·Component 참조 이해
- 클래스 / 상속 / 가상 함수 → Unreal Gameplay Framework 이해
- 헤더 / 소스 분리 → UE C++ 모듈 구조와 Include 관리
- 컨테이너 → `TArray`, `TMap` 등 Unreal Container 이해의 기반
- 객체 수명과 책임 → Actor Lifetime 및 상태 소유권 설계로 확장

## Reading Policy

월별 README는 해당 시기의 상세 개념 Index로 유지합니다. 이 페이지에서는 포트폴리오 리뷰어가 **학습 순서와 Unreal Engine으로의 연결점**만 빠르게 확인할 수 있도록 요약합니다.
