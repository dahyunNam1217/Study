\# C++ Additional Study



C++ 기본 문법과 객체지향 프로그래밍 학습 이후, \*\*STL과 C++의 추가적인 언어 기능 및 활용 방법\*\*을 학습하며 작성한 예제 코드를 정리한 학습 기록입니다.



`std::sort`, `std::string`과 같은 표준 라이브러리 활용부터 `auto`, 정적/동적 바인딩, Delegate 개념, C++ 파일 스트림까지 예제 코드를 직접 작성하며 동작 방식을 확인했습니다.



\---



\## 📚 학습 내용



| 파일                 | 주제           | 주요 학습 내용                                          |

| ------------------ | ------------ | ------------------------------------------------- |

| `01\_Sort알고리즘.cpp`  | STL Sort     | `std::sort`, 배열/Vector 정렬, 비교 함수, 연산자 오버로딩        |

| `02\_String클래스.cpp` | std::string  | 문자열 생성·검색·수정·비교 및 주요 멤버 함수                        |

| `03\_숫자문자변환함수.cpp`  | 문자열 ↔ 숫자 변환  | 문자열과 숫자 자료형 간 변환                                  |

| `04\_반올림\_버림.cpp`    | 수학 함수        | 반올림, 올림, 버림 등의 실수 처리                              |

| `05\_Auto.cpp`      | auto         | 타입 추론, Iterator, Reference, Range-based for       |

| `06\_바인딩.cpp`       | Binding      | Static Binding, Dynamic Binding, Virtual Function |

| `07\_델리게이트.cpp`     | Delegate     | 위임 개념, Delegator / Delegate 구조                    |

| `08\_파일입출력.cpp`     | C++ File I/O | `ifstream`, `ofstream`, `getline`, 파일 읽기/쓰기       |



\---



\# 🔢 01. STL Sort Algorithm



C++ STL `<algorithm>`에서 제공하는 `std::sort()`를 이용하여 데이터를 정렬하는 방법을 학습했습니다.



기본적인 오름차순 정렬뿐만 아니라 배열과 `vector`, 비교 함수, 연산자 오버로딩을 이용한 사용자 정의 객체 정렬까지 실습했습니다.



\### 기본 정렬



```cpp

sort(arr, arr + 10);

```



`std::sort()`가 `\[first, last)` 형태의 범위를 사용하기 때문에 시작 Iterator는 포함하고 마지막 Iterator는 포함하지 않는다는 점을 학습했습니다.



\### 내림차순 정렬



```cpp

sort(v.begin(), v.end(), greater<int>());

```



\### 사용자 정의 비교 함수



```cpp

bool compare(Student a, Student b)

{

&#x20;   if (a.name == b.name)

&#x20;       return a.age < b.age;



&#x20;   return a.name < b.name;

}

```



이름이 동일하면 나이를 기준으로, 이름이 다르면 이름을 기준으로 정렬하는 등 \*\*정렬 기준을 직접 정의하는 방법\*\*을 실습했습니다.



\### Operator Overloading을 이용한 정렬



```cpp

bool operator<(Student s) const

{

&#x20;   if (name == s.name)

&#x20;       return age < s.age;



&#x20;   return name < s.name;

}

```



사용자 정의 클래스에 `<` 연산자를 정의하여 `std::sort()`가 객체를 비교할 수 있도록 구성하는 방법도 학습했습니다.



\---



\# 🔤 02. std::string



C 스타일의 문자 배열뿐만 아니라 C++ 표준 라이브러리의 `std::string`을 이용하여 문자열을 관리하는 방법을 학습했습니다.



\### 주요 함수



```text

size()

length()

capacity()



at()

front()

back()



find()

find\_first\_of()

find\_last\_of()



substr()

replace()



clear()

empty()



push\_back()

pop\_back()



c\_str()



begin()

end()

```



\### 문자열 검색



```cpp

if (str.find("cdef") != string::npos)

{

&#x20;   cout << "문자열을 찾았습니다." << endl;

}

```



검색 결과와 `std::string::npos`를 비교하여 특정 문자열의 존재 여부를 확인하는 방법을 학습했습니다.



\### 문자열 추출



```cpp

string str = "String";



cout << str.substr(3, 2);

```



\### 문자열 수정



```cpp

str.replace(3, 2, "Example");

```



또한 `+`, `+=`, `==`, `!=`, `<`, `>` 등의 연산자를 이용하여 문자열을 결합하거나 비교할 수 있다는 점을 확인했습니다.



\---



\# 🔄 03. Number \& String Conversion



프로그램에서 입력받은 문자열을 숫자로 사용하거나 숫자를 문자열 형태로 출력해야 하는 상황을 고려하여 \*\*숫자와 문자열 간 자료형 변환 방법\*\*을 학습했습니다.



문자열 데이터를 정수 또는 실수 자료형으로 변환하고, 반대로 숫자 데이터를 문자열로 변환하는 과정을 예제를 통해 확인했습니다.



이를 통해 외부 입력이나 파일 데이터처럼 문자열 형태로 들어오는 데이터를 프로그램 내부에서 계산 가능한 값으로 변환하는 기본적인 방법을 학습했습니다.



\---



\# 📐 04. Rounding \& Truncation



실수 연산 과정에서 필요한 \*\*반올림, 올림, 버림 처리\*\*를 학습했습니다.



부동소수점 값을 원하는 방식으로 정수 또는 특정 자릿수에 맞춰 처리하는 방법을 예제를 통해 확인했습니다.



이 과정에서 실수 자료형을 출력하거나 계산할 때 값의 표현 방법과 수치 처리 방식이 중요하다는 점을 학습했습니다.



\---



\# 🧩 05. auto \& Range-based for



컴파일러가 초기화 값을 기반으로 변수의 자료형을 추론하는 `auto` 키워드를 학습했습니다.



```cpp

auto a1 = 10;

auto a2 = 10.5f;

auto a3 = 'c';

```



복잡한 Iterator 타입을 직접 작성하는 대신 `auto`를 사용하는 방법도 실습했습니다.



```cpp

for (auto iter = v.begin(); iter != v.end(); iter++)

{

&#x20;   cout << \*iter << endl;

}

```



\## Range-based for



C++의 범위 기반 반복문도 함께 학습했습니다.



```cpp

for (auto elem : v)

{

&#x20;   cout << elem << endl;

}

```



원본 값을 직접 변경해야 하는 경우에는 Reference를 사용할 수 있다는 점을 확인했습니다.



```cpp

for (auto\& elem : v)

{

&#x20;   elem \*= 2;

}

```



이를 통해 다음 두 방식의 차이를 학습했습니다.



```text

auto elem   → 값을 복사하여 사용

auto\& elem  → 원본 요소를 참조

```



\---



\# 🔗 06. Static \& Dynamic Binding



함수 호출과 실제 실행될 함수가 연결되는 \*\*Binding\*\*의 개념을 학습했습니다.



\## Static Binding



컴파일 시점에 호출할 함수가 결정되는 정적 바인딩을 확인했습니다.



```cpp

Parents p;



p.func();

```



\## Dynamic Binding



`virtual` 함수와 부모 클래스 포인터를 이용하여 런타임에 실제 객체에 따라 호출할 함수가 결정되는 동적 바인딩을 실습했습니다.



```cpp

Parents\* p = new Child;



p->func();

```



부모 클래스의 함수가 `virtual`인 경우 실제 객체가 `Child`라면 자식 클래스에서 재정의한 함수가 호출되는 것을 확인했습니다.



이를 통해 앞서 학습한 \*\*상속, Virtual Function, Polymorphism이 실제 함수 호출 과정에서 어떻게 연결되는지\*\* 추가적으로 학습했습니다.



\---



\# 📡 07. Delegate



특정 객체가 작업을 직접 수행하는 대신 다른 객체에게 처리를 위임하는 \*\*Delegate 개념\*\*을 학습했습니다.



실습 코드에서는 공통 인터페이스 역할을 하는 추상 클래스를 정의하고 여러 구현 클래스를 구성했습니다.



```cpp

class Car

{

public:

&#x20;   virtual void Info() = 0;

};

```



Delegator는 내부에 실제 작업을 담당할 객체를 가리키는 포인터를 가지고 있습니다.



```cpp

class Delegator : public Car

{

private:

&#x20;   Car\* m\_instance;

};

```



그리고 실행 중 실제 처리를 담당하는 객체를 교체하는 구조를 실습했습니다.



```text

Delegator

&#x20;   │

&#x20;   └─ Car\*

&#x20;       │

&#x20;       ├─ carOne

&#x20;       │

&#x20;       └─ carTwo

```



이를 통해 \*\*공통 인터페이스를 통해 실제 동작 객체를 교체하고 호출을 위임하는 구조\*\*를 확인했습니다.



\---



\# 📁 08. C++ File I/O



C에서 사용했던 `FILE\*`, `fopen()`, `fclose()` 방식에 이어 C++의 `<fstream>`을 이용한 파일 입출력을 학습했습니다.



\## ifstream



파일의 데이터를 프로그램으로 읽어오는 Input File Stream입니다.



```cpp

ifstream readFile;



readFile.open("words.txt");

```



파일이 정상적으로 열렸는지 확인하는 방법도 실습했습니다.



```cpp

if (readFile.is\_open())

{

&#x20;   // File Read

}

```



\### getline



```cpp

string str;



getline(readFile, str);

```



파일에서 한 줄씩 문자열을 읽어 `std::string`으로 처리하는 방법을 학습했습니다.



\---



\## ofstream



프로그램의 데이터를 파일에 기록하는 Output File Stream을 학습했습니다.



```cpp

ofstream writeFile;



writeFile.open("write.txt");

```



`std::string` 데이터를 파일에 기록할 때 `c\_str()`을 이용해 C 스타일 문자열 포인터를 얻는 방법도 확인했습니다.



```cpp

writeFile.write(str.c\_str(), str.size());

```



\---



\## 파일 존재 여부에 따른 처리



`words2.txt` 예제에서는 파일이 존재하는 경우 기존 데이터를 읽어 `vector<string>`에 저장하고, 파일을 열 수 없는 경우 기본 데이터를 새로운 파일에 기록하도록 구성했습니다.



```text

words2.txt

&#x20;    │

&#x20;    ├─ 파일 존재

&#x20;    │     ↓

&#x20;    │   ifstream

&#x20;    │     ↓

&#x20;    │   getline()

&#x20;    │     ↓

&#x20;    │   vector<string>

&#x20;    │

&#x20;    └─ 파일 없음

&#x20;          ↓

&#x20;       ofstream

&#x20;          ↓

&#x20;      기본 데이터 저장

```



이를 통해 \*\*파일 읽기와 쓰기를 하나의 프로그램 흐름 안에서 함께 사용하는 방법\*\*을 실습했습니다.



\---



\# 🧠 학습 흐름



```text

C++ Basic / OOP

&#x20;       │

&#x20;       ▼

STL Algorithm

&#x20;└─ std::sort

&#x20;       │

&#x20;       ▼

std::string

&#x20;       │

&#x20;       ├─ 검색

&#x20;       ├─ 수정

&#x20;       ├─ 비교

&#x20;       └─ 변환

&#x20;       │

&#x20;       ▼

Number / String Conversion

&#x20;       │

&#x20;       ▼

Numeric Processing

&#x20;       │

&#x20;       ▼

auto

&#x20;├─ Iterator

&#x20;├─ Reference

&#x20;└─ Range-based for

&#x20;       │

&#x20;       ▼

Binding

&#x20;├─ Static Binding

&#x20;└─ Dynamic Binding

&#x20;       │

&#x20;       ▼

Delegate

&#x20;       │

&#x20;       ▼

C++ File Stream

&#x20;├─ ifstream

&#x20;└─ ofstream

```



\---



\# 📁 File Structure



```text

CPP(z\_add)/

├─ 01\_Sort알고리즘.cpp

├─ 02\_String클래스.cpp

├─ 03\_숫자문자변환함수.cpp

├─ 04\_반올림\_버림.cpp

├─ 05\_Auto.cpp

├─ 06\_바인딩.cpp

├─ 07\_델리게이트.cpp

├─ 08\_파일입출력.cpp

├─ words.txt

├─ words2.txt

└─ write.txt

```



\---



\# 🛠 Development Environment



\* \*\*Language\*\* : C++

\* \*\*IDE\*\* : Visual Studio

\* \*\*Platform\*\* : Windows

\* \*\*Type\*\* : Console Application

\* \*\*Standard Library\*\* : C++ STL



\---



\# 🎯 학습 목표



C++ 기본 문법과 객체지향 프로그래밍 학습 이후 실제 프로그램 작성에 활용되는 \*\*C++ 표준 라이브러리와 추가적인 언어 기능을 익히는 것\*\*을 목표로 학습했습니다.



특히 다음 내용을 중점적으로 학습했습니다.



\* STL Algorithm 활용

\* `std::string`을 이용한 문자열 처리

\* 문자열과 숫자 자료형 간 변환

\* 실수 값 처리

\* `auto`와 타입 추론

\* Iterator와 Range-based for

\* Static / Dynamic Binding

\* Virtual Function을 이용한 다형성

\* 객체 간 동작 위임

\* `ifstream` / `ofstream`을 이용한 파일 입출력



기존에 학습한 \*\*클래스, 상속, 가상 함수, 연산자 오버로딩 등의 C++ 문법을 STL 및 실제 데이터 처리 방식과 연결하여 활용하는 과정\*\*을 학습했습니다.

## 소스 찾아보기

- 전체 예제 [CPP(z_add)](CPP/CPP%28z_add%29/) (.cpp 8개)
- 대표 예제 [01_Sort알고리즘.cpp](CPP/CPP%28z_add%29/01_Sort%EC%95%8C%EA%B3%A0%EB%A6%AC%EC%A6%98.cpp) · [02_String클래스.cpp](CPP/CPP%28z_add%29/02_String%ED%81%B4%EB%9E%98%EC%8A%A4.cpp) · [08_파일입출력.cpp](CPP/CPP%28z_add%29/08_%ED%8C%8C%EC%9D%BC%EC%9E%85%EC%B6%9C%EB%A0%A5.cpp)
- 학습 흐름 [연간 목차](../README.md) · [10월](../10/README.md) · [12월](../12/README.md)
