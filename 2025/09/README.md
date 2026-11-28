\# C 심화학습



C 언어 기초 학습 이후 \*\*파일 입출력, 메모리 구조, 전처리기, 매크로, 인라인 함수, `typedef` 등 추가적인 C 언어 문법과 기능\*\*을 학습하며 작성한 예제 코드입니다.



각 기능의 동작 원리를 작은 예제를 직접 작성하고 실행하며 확인하는 방식으로 학습했습니다.



\---



\## 📚 학습 내용



| 파일                 | 주제             | 주요 학습 내용                                                            |

| ------------------ | -------------- | ------------------------------------------------------------------- |

| `1\_파일입출력.cpp`      | 파일 입출력         | 텍스트/바이너리 파일, `FILE\*`, `fopen`, `fclose`, `fread`, `fwrite`, `fseek` |

| `2\_공용체\_열거형.cpp`    | Union / Enum   | 공용체의 메모리 공유 방식, 열거형을 이용한 값의 의미 표현                                   |

| `3\_변수의생존여건.cpp`    | 변수의 생존 기간      | 지역 변수, 전역 변수, 정적 변수의 범위와 생존 기간                                      |

| `4\_파일 나누기.cpp/.h`  | 소스 코드 분리       | 헤더와 소스 파일의 역할, 선언과 구현 분리                                            |

| `5\_전처리기\_선행처리문.cpp` | 전처리기           | `#include`, `#define`, 조건부 컴파일, `#pragma`                           |

| `6\_매크로\_인라인함수.cpp`  | Macro / Inline | 함수형 매크로, 매크로 연산자, 인라인 함수                                            |

| `7\_각종키워드.cpp`      | typedef        | 타입 별칭, 배열 타입, 함수 포인터 타입 정의                                          |



\---



\## 📂 01. File I/O



C의 `FILE\*` 스트림을 이용한 \*\*텍스트 및 바이너리 파일 입출력\*\*을 학습했습니다.



\### 주요 내용



\* 텍스트 파일과 바이너리 파일의 차이

\* `fopen()`을 통한 파일 열기

\* `fclose()`를 통한 파일 닫기

\* `fputs()`, `fgetc()` 등을 이용한 텍스트 처리

\* `fread()`, `fwrite()`를 이용한 바이너리 데이터 처리

\* `fseek()`를 이용한 파일 포인터 위치 제어

\* `SEEK\_SET`, `SEEK\_CUR`, `SEEK\_END`

\* `EOF`를 이용한 파일 끝 판별



파일을 읽으면서 ASCII 코드 값을 이용해 \*\*영문 대문자와 소문자를 서로 변환한 뒤 다시 파일에 기록하는 예제\*\*도 구현했습니다.



\---



\## 🧩 02. Union \& Enum



\### Union



`union`을 이용해 여러 멤버가 \*\*동일한 메모리 공간을 공유하는 방식\*\*을 확인했습니다.



하나의 메모리 영역을 서로 다른 크기의 자료형으로 접근하면서 저장된 데이터가 어떻게 해석되는지 실습했습니다.



\### Enum



`enum`을 이용해 단순한 정수 값에 의미 있는 이름을 부여하는 방법을 학습했습니다.



```cpp

enum Days

{

&#x20;   Sunday,

&#x20;   Monday,

&#x20;   Tuesday,

&#x20;   Wednesday,

&#x20;   Thursday,

&#x20;   Friday,

&#x20;   Saturday

};

```



단순히 `0`, `1`, `2`와 같은 값을 사용하는 것보다 `Idle`, `Attack`, `Die`처럼 상태에 의미를 부여함으로써 코드의 의도를 명확하게 표현할 수 있다는 점을 학습했습니다.



\---



\## ⏱ 03. Variable Lifetime \& Scope



변수가 선언되는 위치와 저장 방식에 따른 \*\*접근 범위와 생존 기간의 차이\*\*를 학습했습니다.



\### 학습한 변수



\* Local Variable

\* Global Variable

\* Static Variable



특히 함수 내부의 일반 지역 변수와 `static` 지역 변수를 비교하며 함수가 종료된 이후에도 데이터가 유지되는 경우를 확인했습니다.



```cpp

int\* function()

{

&#x20;   static int value = 2;

&#x20;   return \&value;

}

```



이를 통해 변수의 \*\*Scope와 Lifetime이 서로 다른 개념\*\*이라는 점을 학습했습니다.



\---



\## 🗂 04. Header / Source Separation



프로그램의 규모가 커졌을 때 하나의 파일에 모든 코드를 작성하지 않고 \*\*선언과 구현을 여러 파일로 분리하는 기본적인 구조\*\*를 학습했습니다.



```text

Header (.h)

&#x20;└─ 함수 선언



Source (.cpp)

&#x20;└─ 함수 구현

```



헤더 파일에는 함수 원형을 선언하고 소스 파일에서 실제 동작을 구현하는 구조를 실습했습니다.



또한 `#pragma once`를 이용해 동일한 헤더 파일이 여러 번 포함되는 것을 방지하는 방법을 학습했습니다.



\---



\## ⚙️ 05. Preprocessor



컴파일 이전 단계에서 처리되는 C/C++의 \*\*전처리 지시문\*\*을 학습했습니다.



\### 주요 전처리 지시문



```cpp

\#include

\#define

\#ifdef

\#ifndef

\#else

\#endif

\#pragma

```



`#ifdef` 등의 조건부 컴파일을 이용하여 특정 매크로의 정의 여부에 따라 서로 다른 코드가 컴파일되도록 구성하는 방법을 실습했습니다.



이를 통해 플랫폼이나 빌드 환경에 따라 코드를 선택적으로 포함할 수 있는 기본 원리를 학습했습니다.



\### Memory Alignment



`#pragma pack` 예제를 통해 구조체 멤버의 크기 합계와 실제 `sizeof()` 결과가 항상 동일하지 않을 수 있다는 점을 확인하고 \*\*구조체 패딩과 메모리 정렬\*\*의 기초를 학습했습니다.



\---



\## 🚀 06. Macro \& Inline Function



\### Function-like Macro



함수처럼 사용할 수 있는 매크로를 작성하고 일반 함수와의 차이를 비교했습니다.



```cpp

\#define SQUARE(x) ((x) \* (x))

```



특히 매크로는 함수 호출이 아니라 \*\*전처리 과정에서 코드가 치환되는 방식\*\*이라는 점과 연산자 우선순위로 인해 예상하지 못한 결과가 발생할 수 있다는 점을 실습했습니다.



\### Macro Operators



추가적으로 다음 매크로 연산자를 학습했습니다.



\* `#` : 매크로 인자를 문자열로 변환

\* `##` : 여러 토큰을 하나로 결합



그리고 다음과 같은 predefined macro도 확인했습니다.



```text

\_\_DATE\_\_

\_\_TIME\_\_

\_\_FILE\_\_

\_\_LINE\_\_

\_\_STDC\_HOSTED\_\_

```



\### Inline Function



매크로 함수와 일반 함수의 차이를 확인한 뒤 인라인 함수의 기본적인 사용 방법을 학습했습니다.



\---



\## 🔤 07. typedef



`typedef`를 이용하여 기존 자료형에 새로운 이름을 부여하는 방법을 학습했습니다.



기본 자료형뿐만 아니라 \*\*배열과 함수 포인터 타입에도 별칭을 정의하는 방법\*\*을 실습했습니다.



```cpp

typedef int CAL\_TYPE;

typedef int Arrays\[10];

typedef int (\*Padd)(int, int);

```



함수 포인터 타입을 정의한 뒤 실제 함수를 가리키고 호출하는 과정도 확인했습니다.



```cpp

Padd ptr = add;



ptr(3, 5);

```



\---



\## 🧠 학습 흐름



```text

C 기본 문법

&#x20;   ↓

파일 입출력

&#x20;   ↓

Union / Enum

&#x20;   ↓

변수 Scope \& Lifetime

&#x20;   ↓

Header / Source 분리

&#x20;   ↓

Preprocessor

&#x20;   ↓

Macro

&#x20;   ↓

Inline Function

&#x20;   ↓

typedef

&#x20;   ↓

Function Pointer

```



\---



\## 📁 File Structure



```text

C(add)/

├─ 1\_파일입출력.cpp

├─ 2\_공용체\_열거형.cpp

├─ 3\_변수의생존여건.cpp

├─ 4\_파일 나누기.cpp

├─ 4\_파일 나누기.h

├─ 5\_전처리기\_선행처리문.cpp

├─ 6\_매크로\_인라인함수.cpp

├─ 7\_각종키워드.cpp

├─ a.txt

├─ aAbBcC.txt

└─ test.dat

```



\---



\## 🛠 Development Environment



\* \*\*Language\*\* : C / C++

\* \*\*IDE\*\* : Visual Studio

\* \*\*Platform\*\* : Windows

\* \*\*Type\*\* : Console Application



\---



\## 🎯 학습 목표



C 언어의 기본 문법에서 한 단계 더 나아가 \*\*파일 처리, 메모리 구조, 코드 분리, 전처리 과정 등 프로그램이 구성되고 처리되는 방식\*\*을 이해하는 것을 목표로 학습했습니다.



특히 이후 C++ 및 Unreal Engine 학습에 필요한 기반을 마련하기 위해 다음 내용을 중점적으로 학습했습니다.



\* 변수의 Scope와 Lifetime

\* 메모리 공유와 정렬

\* Header / Source 분리

\* 조건부 컴파일

\* Macro와 Inline Function

\* `typedef`

\* Function Pointer

## 소스 찾아보기

- 전체 예제 [C(add)](C/C%28add%29/) (.cpp 7개)
- 대표 예제 [1_파일입출력.cpp](C/C%28add%29/1_%ED%8C%8C%EC%9D%BC%EC%9E%85%EC%B6%9C%EB%A0%A5.cpp) · [3_변수의생존여건.cpp](C/C%28add%29/3_%EB%B3%80%EC%88%98%EC%9D%98%EC%83%9D%EC%A1%B4%EC%97%AC%EA%B1%B4.cpp) · [5_전처리기_선행처리문.cpp](C/C%28add%29/5_%EC%A0%84%EC%B2%98%EB%A6%AC%EA%B8%B0_%EC%84%A0%ED%96%89%EC%B2%98%EB%A6%AC%EB%AC%B8.cpp)
- 학습 흐름 [연간 목차](../README.md) · [08월](../08/README.md) · [10월](../10/README.md)
