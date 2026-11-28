\# C++ Programming Study



C 언어 학습 이후 \*\*C++의 기본 문법과 객체지향 프로그래밍(Object-Oriented Programming)\*\*을 학습하며 작성한 예제 코드를 정리한 학습 기록입니다.



C++의 입출력과 `namespace`부터 시작하여 클래스, 생성자/소멸자, 참조자, 상속, 가상 함수, 연산자 오버로딩, 템플릿, 예외 처리까지 단계적으로 학습했습니다.



마지막에는 학습한 기본 문법을 활용하여 간단한 \*\*로또 번호 생성 프로그램\*\*을 구현했습니다.



\---



\## 📚 학습 내용



| Study | 주제                   | 주요 학습 내용                                         |

| ----- | -------------------- | ------------------------------------------------ |

| 00    | C++ 기본 입출력           | `iostream`, `std::cout`, `std::cin`, `std::endl` |

| 01    | Namespace            | 이름 공간, 이름 충돌 방지, `using namespace`               |

| 02    | 함수 오버로딩              | 동일한 함수명과 서로 다른 매개변수를 이용한 함수 정의                   |

| 03    | New / Delete         | C++ 동적 메모리 할당과 해제                                |

| 04    | 구조체                  | C와 C++ 구조체 비교 및 데이터 관리                           |

| 05    | 클래스                  | Class, Object, Instance, 접근 지정자, 캡슐화             |

| 06    | 생성자 / 소멸자            | 객체 생성과 소멸 과정, 초기화                                |

| 07    | 참조자                  | Reference, 주소 공유, 참조 전달                          |

| 08    | Bool                 | `bool`, `true`, `false`, 논리값 처리                  |

| 09    | Friend               | `friend class`, 클래스 간 private 멤버 접근              |

| 10    | 상속                   | 부모/자식 클래스, 멤버 초기화 리스트, 접근 제어                     |

| 11    | 객체 배열                | 객체 배열 생성 및 객체 단위 데이터 관리                          |

| 12    | Overriding / Virtual | 함수 오버라이딩, 가상 함수, 다형성                             |

| 13    | 연산자 오버로딩             | 객체에 대한 연산자 동작 재정의                                |

| 14    | Template             | 함수 템플릿, 클래스 템플릿                                  |

| 15    | 예외 처리                | `try`, `throw`, `catch`를 이용한 예외 처리               |

| 16    | 로또 프로그램              | 배열, 난수, 반복문 등을 활용한 응용 프로그램                       |



\---



\# 🧩 주요 학습 내용



\## 01. C++ 기본 입출력



C에서 사용했던 `printf`, `scanf`와 별도로 C++ 표준 입출력 스트림을 사용하는 방법을 학습했습니다.



```cpp

std::cout << "Hello World!" << std::endl;



std::cin >> name >> age;

```



주요 학습 내용:



\* `<iostream>`

\* `std::cout`

\* `std::cin`

\* `std::endl`

\* 스트림 연산자 `<<`, `>>`



\---



\## 02. Namespace



여러 함수나 클래스에서 동일한 이름을 사용할 때 발생할 수 있는 \*\*이름 충돌을 방지하기 위한 Namespace\*\*를 학습했습니다.



```cpp

namespace A

{

&#x20;   void Print();

}



namespace B

{

&#x20;   void Print();

}

```



또한 `std::cout`과 같이 표준 라이브러리가 `std` Namespace 내부에 존재한다는 점과 `using namespace`의 사용 방법을 학습했습니다.



\---



\## 03. Function Overloading



C++에서는 함수의 이름이 동일하더라도 \*\*매개변수의 개수 또는 자료형이 다르면 서로 다른 함수로 정의할 수 있음\*\*을 학습했습니다.



```cpp

int add(int a, int b);

double add(double a, double b);

float add(float a, float b);

int add(int a, int b, int c);

```



이를 통해 하나의 기능을 동일한 함수 이름으로 표현하면서 여러 자료형이나 입력 형태에 대응하는 방법을 실습했습니다.



\---



\## 04. Dynamic Memory - new / delete



C에서 사용했던 `malloc()` / `free()`와 C++의 `new` / `delete`를 비교하며 동적 메모리 관리 방법을 학습했습니다.



```cpp

int\* ptr = new int;



delete ptr;

```



배열 형태의 동적 메모리 할당과 해제도 함께 학습했습니다.



```cpp

int\* arr = new int\[size];



delete\[] arr;

```



이를 통해 \*\*Heap 영역에 필요한 만큼 메모리를 동적으로 할당하고 직접 해제하는 기본 원리\*\*를 학습했습니다.



\---



\## 05. Struct



C에서 사용했던 구조체와 C++의 구조체를 비교하며 여러 종류의 데이터를 하나의 타입으로 묶어 관리하는 방법을 복습했습니다.



```cpp

struct StudentData

{

&#x20;   char name\[15];

&#x20;   int id;

&#x20;   int age;

&#x20;   char phoneNumber\[14];

};

```



구조체 배열을 이용하여 여러 학생의 데이터를 객체 단위로 관리하는 예제도 작성했습니다.



\---



\# 🏗 Object-Oriented Programming



\## 06. Class



C++의 핵심인 \*\*객체지향 프로그래밍(OOP)\*\*의 기본 개념과 클래스를 학습했습니다.



```cpp

class Student

{

private:

&#x20;   int id;

&#x20;   int age;



public:

&#x20;   void SetInfo();

&#x20;   void ShowInfo();

};

```



주요 개념:



\* Class

\* Object

\* Instance

\* Member Variable

\* Member Function

\* `private`

\* `public`

\* Encapsulation



데이터와 해당 데이터를 처리하는 함수를 하나의 클래스 내부에서 관리하는 구조를 학습했습니다.



\---



\## 07. Constructor / Destructor



객체가 생성되고 소멸되는 과정에서 자동으로 호출되는 \*\*생성자와 소멸자\*\*를 학습했습니다.



```cpp

class Student

{

public:

&#x20;   Student();

&#x20;   \~Student();

};

```



이를 통해 객체의 생명주기와 초기화 과정을 이해하고 생성 시점에 필요한 데이터를 설정하는 방법을 실습했습니다.



\---



\## 08. Reference



기존 변수의 별칭으로 사용할 수 있는 \*\*참조자(Reference)\*\*를 학습했습니다.



```cpp

int num1 = 50;

int\& num2 = num1;

```



`num1`과 `num2`의 주소를 비교하면서 두 이름이 동일한 데이터를 참조한다는 것을 직접 확인했습니다.



또한 함수 호출 과정에서 참조자를 이용하여 원본 데이터를 수정하는 \*\*Call by Reference\*\* 방식도 학습했습니다.



\---



\## 09. Bool



C++에서 제공하는 논리 자료형인 `bool`을 학습했습니다.



```cpp

bool isMax = true;

bool isDead = false;

```



`true`와 `false`를 이용해 프로그램의 상태나 조건을 명확하게 표현하는 방법을 실습했습니다.



\---



\## 10. Friend



특정 클래스가 다른 클래스의 `private` 영역에 접근할 수 있도록 허용하는 `friend`를 학습했습니다.



```cpp

class A

{

&#x20;   friend class B;



private:

&#x20;   int data;

};

```



접근 지정자의 기본 원칙과 함께 특정 상황에서 클래스 간 접근 권한을 부여하는 방법을 확인했습니다.



\---



\# 🧬 Inheritance \& Polymorphism



\## 11. Inheritance



기존 클래스의 데이터와 기능을 새로운 클래스가 물려받는 \*\*상속(Inheritance)\*\*을 학습했습니다.



```cpp

class Parent

{

};



class Child : public Parent

{

};

```



상속 과정에서 사용되는 접근 지정자와 부모/자식 클래스의 관계를 학습했습니다.



\### Member Initializer



생성자에서 멤버 변수를 초기화하는 \*\*멤버 초기화 리스트(Member Initializer List)\*\*도 함께 학습했습니다.



```cpp

Student(int id, int age)

&#x20;   : id(id), age(age)

{

}

```



\---



\## 12. Object Array



하나의 클래스 타입으로 여러 객체를 생성하여 배열 형태로 관리하는 방법을 학습했습니다.



```cpp

Student students\[3];

```



각 객체가 독립적으로 자신의 멤버 데이터를 가지며 배열을 통해 여러 객체를 반복적으로 처리하는 방법을 실습했습니다.



\---



\## 13. Overriding \& Virtual Function



상속받은 부모 클래스의 함수를 자식 클래스에서 다시 정의하는 \*\*함수 오버라이딩(Overriding)\*\*을 학습했습니다.



```cpp

class A

{

public:

&#x20;   virtual void Print();

};



class B : public A

{

public:

&#x20;   void Print() override;

};

```



특히 `virtual` 함수를 통해 \*\*부모 클래스 포인터/참조를 이용하면서 실제 객체 타입에 맞는 함수가 실행되는 런타임 다형성\*\*의 기본 원리를 학습했습니다.



\---



\# ⚙️ Advanced C++ Basics



\## 14. Operator Overloading



기본 자료형에서 사용하는 연산자를 사용자 정의 클래스에서도 사용할 수 있도록 \*\*연산자의 동작을 재정의하는 방법\*\*을 학습했습니다.



```cpp

NUMBOX operator+(const NUMBOX\& other);

```



이를 통해 다음과 같은 객체 간 연산을 직접 정의할 수 있음을 학습했습니다.



```cpp

NUMBOX result = nb1 + nb2;

```



\---



\## 15. Template



자료형에 따라 동일한 함수를 반복해서 작성하지 않고 하나의 코드로 여러 자료형을 처리할 수 있는 \*\*Template\*\*을 학습했습니다.



\### Function Template



```cpp

template <typename T>

void Swap(T\& a, T\& b)

{

&#x20;   T temp = a;

&#x20;   a = b;

&#x20;   b = temp;

}

```



이를 통해 `int`, `double` 등 서로 다른 자료형에서도 동일한 알고리즘을 재사용하는 방법을 학습했습니다.



함수 템플릿뿐만 아니라 \*\*클래스 템플릿의 기본 구조\*\*도 함께 학습했습니다.



\---



\## 16. Exception Handling



프로그램 실행 중 발생할 수 있는 예외 상황을 처리하기 위한 C++의 예외 처리 구조를 학습했습니다.



```cpp

try

{

&#x20;   // 예외가 발생할 수 있는 코드

}

catch (...)

{

&#x20;   // 예외 처리

}

```



주요 키워드:



\* `try`

\* `throw`

\* `catch`



정상적인 프로그램 흐름과 예외 상황을 분리하여 처리하는 기본적인 방법을 실습했습니다.



\---



\# 🎰 Mini Project - Lotto Number Generator



학습한 C/C++ 기본 문법을 활용하여 \*\*로또 번호 생성 콘솔 프로그램\*\*을 구현했습니다.



프로그램에서는 다음 요소를 활용했습니다.



\* 배열

\* 반복문

\* 조건문

\* 난수 생성

\* 중복 검사

\* 콘솔 출력

\* Windows Console API



```cpp

int lotto\[6] = { 1, 2, 3, 4, 5, 6 };

```



또한 Windows Console API의 `SetConsoleTextAttribute()`를 이용하여 콘솔 출력 색상을 변경하는 기능도 실습했습니다.



\---



\# 🧠 학습 흐름



```text

C Programming

&#x20;     │

&#x20;     ▼

C++ 기본 입출력

&#x20;     │

&#x20;     ▼

Namespace

&#x20;     │

&#x20;     ▼

Function Overloading

&#x20;     │

&#x20;     ▼

new / delete

&#x20;     │

&#x20;     ▼

Struct

&#x20;     │

&#x20;     ▼

Class

&#x20;     │

&#x20;     ├─ Constructor / Destructor

&#x20;     ├─ Reference

&#x20;     └─ Friend

&#x20;     │

&#x20;     ▼

Inheritance

&#x20;     │

&#x20;     ├─ Object Array

&#x20;     ├─ Overriding

&#x20;     └─ Virtual Function

&#x20;     │

&#x20;     ▼

Operator Overloading

&#x20;     │

&#x20;     ▼

Template

&#x20;     │

&#x20;     ▼

Exception Handling

&#x20;     │

&#x20;     ▼

Mini Project

&#x20;  └─ Lotto Number Generator

```



\---



\# 🛠 Development Environment



\* \*\*Language\*\* : C++

\* \*\*IDE\*\* : Visual Studio

\* \*\*Platform\*\* : Windows

\* \*\*Type\*\* : Console Application



\---



\# 🎯 학습 목표



C 언어에서 학습한 절차적 프로그래밍과 메모리 개념을 기반으로 C++의 기능을 익히고, \*\*객체지향 프로그래밍의 기본 구조를 이해하는 것\*\*을 목표로 학습했습니다.



특히 이후 Unreal Engine C++ 프로그래밍의 기반이 되는 다음 개념을 중점적으로 학습했습니다.



\* Class / Object

\* Encapsulation

\* Constructor / Destructor

\* Reference

\* Inheritance

\* Function Overriding

\* Virtual Function

\* Polymorphism

\* Operator Overloading

\* Template

\* Exception Handling



이를 통해 단순한 문법 사용에서 나아가 \*\*데이터와 기능을 객체 단위로 구성하고 클래스 간 관계를 설계하는 C++ 프로그래밍의 기초\*\*를 학습했습니다.

## 소스 찾아보기

- 전체 예제 [CPP](CPP/CPP/) (.cpp 17개)
- 대표 예제 [12_상속오버라이딩_가상함수.cpp](CPP/CPP/12_%EC%83%81%EC%86%8D%EC%98%A4%EB%B2%84%EB%9D%BC%EC%9D%B4%EB%94%A9_%EA%B0%80%EC%83%81%ED%95%A8%EC%88%98.cpp) · [14_템플릿.cpp](CPP/CPP/14_%ED%85%9C%ED%94%8C%EB%A6%BF.cpp)
- 학습 흐름 [연간 목차](../README.md) · [09월](../09/README.md) · [11월](../11/README.md)
