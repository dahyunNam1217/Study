\# C Programming Study



C 언어의 기본 문법부터 메모리 관리까지 단계적으로 학습하며 작성한 예제 코드와 실습 프로젝트를 정리한 저장소입니다.



단순히 문법을 익히는 것에 그치지 않고, 배열·함수·포인터·구조체·동적 메모리 등의 개념을 작은 예제를 통해 직접 구현하고 마지막에는 콘솔 게임 제작을 통해 학습한 내용을 종합적으로 활용했습니다.



\---



\## 📚 학습 내용



| Study   | 주제            | 주요 학습 내용                              |

| ------- | ------------- | ------------------------------------- |

| Study00 | 개발 환경 및 기본 설정 | Visual Studio 사용법, 컴파일, 디버깅, 프로젝트 설정  |

| Study01 | 출력 / 입력       | `printf`, `scanf`, 변수, 기본 자료형         |

| Study02 | 연산자 / 수식      | 사칙연산, 나머지 연산, 증감 연산자                  |

| Study03 | 논리 / 비트 연산    | 논리 연산자, 복합 대입 연산자, 비트 연산              |

| Study04 | 비트 이동         | `<<`, `>>` 비트 시프트 연산                  |

| Study05 | 반복문           | `for`, 반복 처리 및 반복문 응용                 |

| Study06 | 배열            | 1차원 배열, 배열 초기화, 반복문을 이용한 배열 처리        |

| Study07 | 문자 / 문자열      | `char`, 문자 배열, 문자열 입출력                |

| Study08 | 이중 반복문        | 중첩 반복문, 좌표 형태의 반복 처리                  |

| Study09 | 2차원 배열        | 2차원 배열 선언, 입력 및 순회                    |

| Study10 | 조건문           | `if`, `else`, 중첩 조건문                  |

| Study11 | 조건문 응용        | 배열과 조건문을 활용한 데이터 판별                   |

| Study12 | 정렬            | 값 교환, 배열 정렬 과정 구현                     |

| Study13 | 함수            | 함수 선언/정의, 매개변수, 반환값, 코드 분리            |

| Study14 | 포인터           | 주소값, 역참조, 포인터를 통한 데이터 접근              |

| Study15 | 구조체           | 여러 데이터를 하나의 자료형으로 관리                  |

| Study16 | 동적 메모리        | `malloc`, `calloc`, `realloc`, `free` |

| Study17 | 주사위 게임        | 난수 생성과 게임 규칙을 활용한 콘솔 게임               |

| Study18 | 공룡 달리기        | 입력, 좌표 이동, 충돌, 점프, 점수 시스템을 활용한 콘솔 게임  |



\---



\## 🎮 Mini Projects



\### 🎲 주사위 게임



`rand()`와 `srand()`를 이용해 주사위 값을 생성하고 플레이어와 컴퓨터의 결과를 비교하는 콘솔 게임을 구현했습니다.



기초 문법에서 학습한 다음 내용을 실제 게임 로직에 적용했습니다.



\* 난수 생성

\* 반복문

\* 조건문

\* 사용자 입력

\* 게임 진행 흐름



\---



\### 🦖 공룡 달리기



콘솔 환경에서 캐릭터가 장애물을 뛰어넘는 간단한 러닝 게임을 구현했습니다.



단순 문법 연습에서 벗어나 여러 기능을 함수로 분리하고 하나의 게임 루프에서 관리하는 구조를 학습했습니다.



주요 구현 요소:



\* Console 좌표 기반 캐릭터 출력

\* 실시간 키 입력

\* 점프 및 중력 처리

\* 장애물 이동

\* 충돌 판정

\* 점수 계산

\* Game Over 처리

\* 기능별 함수 분리



```cpp

void StartGameInfo();

void DrawGameOver(int score);



void SetConsoleView();

void GotoXY(int x, int y);

bool isCollision(int treeX, int dinoY);

int GetKeyDown();



void DrawDino(int dinoY);

void DrawTree(int treeX);

```



특히 `Study18`에서는 프로그램의 기능을 여러 함수로 나누어 관리하면서 \*\*게임 루프와 기능 단위 코드 분리의 기초\*\*를 경험했습니다.



\---



\## 🧩 학습 흐름



```text

입출력 / 변수

&#x20;       ↓

연산자

&#x20;       ↓

조건문 / 반복문

&#x20;       ↓

배열 / 문자열

&#x20;       ↓

2차원 배열

&#x20;       ↓

정렬

&#x20;       ↓

함수

&#x20;       ↓

포인터

&#x20;       ↓

구조체

&#x20;       ↓

동적 메모리

&#x20;       ↓

Mini Project

&#x20;├─ 주사위 게임

&#x20;└─ 공룡 달리기

```



\---



\## 🛠 Development Environment



\* Language : C / 일부 C++ 문법

\* IDE : Visual Studio

\* Platform : Windows

\* Type : Console Application



\---



\## 📁 File Structure



```text

C/

├─ Study00.cpp

├─ Study01(출력\_입력).cpp

├─ Study02(연산자\_수식).cpp

├─ Study03(논리\_비트연산).cpp

├─ Study04(비트이동).cpp

├─ Study05(반복).cpp

├─ Study06(배열).cpp

├─ Study07(문자출력).cpp

├─ Study08(이중반복문).cpp

├─ Study09(이차원배열).cpp

├─ Study10(조건문).cpp

├─ Study11(조건문응용).cpp

├─ Study12(정렬).cpp

├─ Study13(함수).cpp

├─ Study14(포인터).cpp

├─ Study15(구조체).cpp

├─ Study16(동적메모리).cpp

├─ Study17(주사위게임).cpp

└─ Study18(공룡달리기).cpp

```



\---



\## 🎯 학습 목표



이 학습을 통해 C 언어의 기본적인 프로그램 구조와 메모리 접근 방식을 이해하고, 이후 C++ 학습에 필요한 기초 프로그래밍 역량을 익히는 것을 목표로 했습니다.



특히 포인터, 구조체, 동적 메모리와 같이 이후 C++ 학습에서도 중요하게 사용되는 개념을 그림으로 그려보고, 직접 코드로 작성하며 학습했습니다.

## 소스 찾아보기

- 전체 예제 [C](C/C/) (.cpp 19개)
- 대표 예제 [Study06(배열).cpp](C/C/Study06%28%EB%B0%B0%EC%97%B4%29.cpp) · [Study13(함수).cpp](C/C/Study13%28%ED%95%A8%EC%88%98%29.cpp) · [Study14(포인터).cpp](C/C/Study14%28%ED%8F%AC%EC%9D%B8%ED%84%B0%29.cpp) · [Study16(동적메모리).cpp](C/C/Study16%28%EB%8F%99%EC%A0%81%EB%A9%94%EB%AA%A8%EB%A6%AC%29.cpp)
- 학습 흐름 [연간 목차](../README.md) · [09월](../09/README.md)
