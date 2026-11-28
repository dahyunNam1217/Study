# C/C++ Fundamentals

2025년 콘솔 예제를 따라 C 문법에서 객체 수명과 STL로 진행한 뒤, 2026년 복습 소스와 Unreal 컨테이너 노트에서 같은 개념을 다시 확인할 수 있습니다.

## 읽는 순서

배열·함수 → 포인터와 할당 → 클래스와 가상 함수 → 템플릿과 STL 순으로 읽습니다. 파일 입출력은 함수와 포인터를 익힌 뒤 독립 실습으로 읽어도 됩니다.

## 기초와 메모리

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| C 기초 | 직접 실습 | 배열 순회, 함수 분리, 포인터로 원본에 접근하는 예제 | [08 목차](../2025/08/README.md) · [Study06(배열).cpp](../2025/08/C/C/Study06%28%EB%B0%B0%EC%97%B4%29.cpp) · [Study13(함수).cpp](../2025/08/C/C/Study13%28%ED%95%A8%EC%88%98%29.cpp) · [Study14(포인터).cpp](../2025/08/C/C/Study14%28%ED%8F%AC%EC%9D%B8%ED%84%B0%29.cpp) |
| 값과 주소 | 개념 정리 | 값·참조·const 참조 전달과 포인터 사용 기준 | [함수의 데이터 전달 방식](../2026/07/TIL/2026-07-13/%ED%95%A8%EC%88%98%EC%9D%98%20%EB%8D%B0%EC%9D%B4%ED%84%B0%20%EC%A0%84%EB%8B%AC%20%EB%B0%A9%EC%8B%9D.md) · [Pointer와 Reference](../2026/07/TIL/2026-07-13/Pointer%EC%99%80%20Reference.md) · [2차원 배열과 메모리 구조](../2026/07/TIL/2026-07-13/2%EC%B0%A8%EC%9B%90%20%EB%B0%B0%EC%97%B4%EA%B3%BC%20%EB%A9%94%EB%AA%A8%EB%A6%AC%20%EA%B5%AC%EC%A1%B0.md) |
| 동적 메모리 | 직접 실습 | 동적 배열을 malloc으로 확보하고 free로 해제 | [Study16(동적메모리).cpp](../2025/08/C/C/Study16%28%EB%8F%99%EC%A0%81%EB%A9%94%EB%AA%A8%EB%A6%AC%29.cpp) · [14_포인터_메모리할당.cpp](../2026/05/00_ConsoleApplication/00_ConsoleApplication/14_%ED%8F%AC%EC%9D%B8%ED%84%B0_%EB%A9%94%EB%AA%A8%EB%A6%AC%ED%95%A0%EB%8B%B9.cpp) |
| 파일과 전처리 | 직접 실습 | FILE 스트림과 조건부 컴파일 | [09 목차](../2025/09/README.md) · [1_파일입출력.cpp](../2025/09/C/C%28add%29/1_%ED%8C%8C%EC%9D%BC%EC%9E%85%EC%B6%9C%EB%A0%A5.cpp) · [5_전처리기_선행처리문.cpp](../2025/09/C/C%28add%29/5_%EC%A0%84%EC%B2%98%EB%A6%AC%EA%B8%B0_%EC%84%A0%ED%96%89%EC%B2%98%EB%A6%AC%EB%AC%B8.cpp) |

## 객체지향과 표준 라이브러리

| 학습 주제 | 자료 유형 | 핵심 내용 | 원본 |
| --- | --- | --- | --- |
| 객체 수명과 다형성 | 직접 실습 | 생성자·소멸자, 기본 클래스 인터페이스를 통한 가상 함수 호출 | [10 목차](../2025/10/README.md) · [6_생성자_소멸자.cpp](../2025/10/CPP/CPP/6_%EC%83%9D%EC%84%B1%EC%9E%90_%EC%86%8C%EB%A9%B8%EC%9E%90.cpp) · [12_상속오버라이딩_가상함수.cpp](../2025/10/CPP/CPP/12_%EC%83%81%EC%86%8D%EC%98%A4%EB%B2%84%EB%9D%BC%EC%9D%B4%EB%94%A9_%EA%B0%80%EC%83%81%ED%95%A8%EC%88%98.cpp) |
| 상속과 이동 | 개념 정리 | virtual 호출과 복사·이동의 차이 | [C++ 상속과 다형성](../2026/07/TIL/2026-07-17/C%2B%2B%20%EC%83%81%EC%86%8D%EA%B3%BC%20%EB%8B%A4%ED%98%95%EC%84%B1.md) · [Move Semantics 기초 (MoveTemp)](../2026/07/TIL/2026-07-17/Move%20Semantics%20%EA%B8%B0%EC%B4%88%20%28MoveTemp%29.md) |
| 템플릿과 예외 | 직접 실습 | 타입에 공통인 Swap과 예외 전달·처리 흐름 | [14_템플릿.cpp](../2025/10/CPP/CPP/14_%ED%85%9C%ED%94%8C%EB%A6%BF.cpp) · [15_예외처리.cpp](../2025/10/CPP/CPP/15_%EC%98%88%EC%99%B8%EC%B2%98%EB%A6%AC.cpp) |
| 표준 라이브러리 | 직접 실습 | std::sort의 비교 함수, std::string, 파일 스트림 | [11 목차](../2025/11/README.md) · [01_Sort알고리즘.cpp](../2025/11/CPP/CPP%28z_add%29/01_Sort%EC%95%8C%EA%B3%A0%EB%A6%AC%EC%A6%98.cpp) · [02_String클래스.cpp](../2025/11/CPP/CPP%28z_add%29/02_String%ED%81%B4%EB%9E%98%EC%8A%A4.cpp) · [08_파일입출력.cpp](../2025/11/CPP/CPP%28z_add%29/08_%ED%8C%8C%EC%9D%BC%EC%9E%85%EC%B6%9C%EB%A0%A5.cpp) |
| 컨테이너 | 직접 실습 | vector·deque·list, 연관 컨테이너 및 스택·큐를 월별 예제에서 비교 | [12 목차](../2025/12/README.md) · [3_STL_리스트.cpp](../2025/12/CPP%28STL%29/CPP%28STL%29/3_STL_%EB%A6%AC%EC%8A%A4%ED%8A%B8.cpp) · [24_STL.cpp](../2026/05/00_ConsoleApplication/00_ConsoleApplication/24_STL.cpp) |
| Unreal 컨테이너 | 개념 정리 | 연속 배열, 키 조회, 중복 제거 요구에 맞는 컨테이너 선택 | [컨테이너 선택과 복잡도](../2026/09/TIL/2026-09-11/%EC%BB%A8%ED%85%8C%EC%9D%B4%EB%84%88%20%EC%84%A0%ED%83%9D%EA%B3%BC%20%EB%B3%B5%EC%9E%A1%EB%8F%84.md) · [TArray 동적 배열](../2026/09/TIL/2026-09-11/TArray%20%EB%8F%99%EC%A0%81%20%EB%B0%B0%EC%97%B4.md) · [TMap 키 값 컨테이너](../2026/09/TIL/2026-09-14/TMap%20%ED%82%A4%20%EA%B0%92%20%EC%BB%A8%ED%85%8C%EC%9D%B4%EB%84%88.md) · [TSet 집합 컨테이너](../2026/09/TIL/2026-09-14/TSet%20%EC%A7%91%ED%95%A9%20%EC%BB%A8%ED%85%8C%EC%9D%B4%EB%84%88.md) · [C++ Template과 static_assert](../2026/09/TIL/2026-09-16/C%2B%2B%20Template%EA%B3%BC%20static_assert.md) |

## 주요 구현 사례

- **연결 리스트 직접 구현** · Node의 next 포인터를 따라 순회합니다. Insert는 노드를 연결하고, deleteNode는 키로 찾은 노드를 리스트에서 분리합니다. printList로 예제의 연결 순서를 출력합니다. [2-1_링크드리스트.cpp](../2025/12/CPP%28STL%29/CPP%28STL%29/2-1_%EB%A7%81%ED%81%AC%EB%93%9C%EB%A6%AC%EC%8A%A4%ED%8A%B8.cpp) · [3_STL_리스트.cpp](../2025/12/CPP%28STL%29/CPP%28STL%29/3_STL_%EB%A6%AC%EC%8A%A4%ED%8A%B8.cpp)

## 관련 주제

객체 수명은 Gameplay로, 참조와 상태 소유권은 Multiplayer로 이어집니다.
[Unreal Gameplay](unreal-gameplay.md) · [Unreal Multiplayer](unreal-multiplayer.md) · [Study 목차](../README.md)
