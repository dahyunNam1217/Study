\# C++ STL Study



C++의 \*\*STL(Standard Template Library)\*\*에서 제공하는 주요 컨테이너와 자료구조를 학습하며 작성한 예제 코드를 정리한 학습 기록입니다.



Sequence Container와 Associative Container의 차이를 이해하고, 각 컨테이너의 데이터 저장 방식과 주요 멤버 함수를 직접 사용하며 적절한 자료구조를 선택하는 방법을 학습했습니다.



\---



\## 📚 학습 내용



| 파일                  | 주제       | 주요 학습 내용                     |

| ------------------- | -------- | ---------------------------- |

| `1\_STL\_Vector.cpp`  | Vector   | 동적 배열, Iterator, 삽입/삭제, 순회   |

| `2\_STL\_Deque.cpp`   | Deque    | 양방향 데이터 삽입/삭제                |

| `3\_STL\_List.cpp`    | List     | 연결 리스트, 노드 기반 데이터 관리         |

| `4\_STL\_Pair클래스.cpp` | Pair     | 두 데이터를 하나의 객체로 관리            |

| `5\_STL\_셋.cpp`       | Set      | Unique Key, 자동 정렬, 검색        |

| `6\_STL\_멀티셋.cpp`     | Multiset | 중복 Key, 범위 검색                |

| `7\_STL\_맵.cpp`       | Map      | Key-Value 데이터 관리             |

| `8\_STL\_멀티맵.cpp`     | Multimap | 중복 Key를 허용하는 Key-Value 관리    |

| `9\_STL\_스택.cpp`      | Stack    | LIFO 자료구조, Adapter Container |



\---



\# 🧩 STL Container



STL 컨테이너는 데이터를 저장하고 관리하기 위한 표준화된 자료구조입니다.



이번 학습에서는 크게 다음과 같은 컨테이너를 다뤘습니다.



```text

STL

│

├─ Sequence Container

│   ├─ vector

│   ├─ deque

│   └─ list

│

├─ Associative Container

│   ├─ set

│   ├─ multiset

│   ├─ map

│   └─ multimap

│

├─ Container Adapter

│   └─ stack

│

└─ Utility

&#x20;   └─ pair

```



\---



\# 📦 01. Vector



`std::vector`를 이용하여 \*\*크기를 동적으로 변경할 수 있는 배열 형태의 컨테이너\*\*를 학습했습니다.



```cpp

vector<int> v;



v.push\_back(10);

v.push\_back(20);

v.push\_back(30);

```



주요 멤버 함수를 사용하여 데이터를 추가하고 삭제하거나 현재 상태를 확인했습니다.



```text

push\_back()

pop\_back()



insert()

erase()

clear()



size()

capacity()

empty()



begin()

end()

```



\## Iterator



STL 컨테이너의 데이터를 순회하기 위한 Iterator의 기본적인 사용법도 함께 학습했습니다.



```cpp

vector<int>::iterator iter;



for (iter = v.begin(); iter != v.end(); iter++)

{

&#x20;   cout << \*iter << endl;

}

```



이를 통해 컨테이너의 실제 구현 방식과 별개로 Iterator를 통해 동일한 형태로 데이터에 접근할 수 있다는 점을 학습했습니다.



\---



\# ↔️ 02. Deque



`std::deque`를 이용하여 컨테이너의 \*\*앞과 뒤 양쪽에서 데이터를 추가하거나 제거하는 방법\*\*을 학습했습니다.



```cpp

deque<int> dq;



dq.push\_front(10);

dq.push\_back(20);

```



주요 함수:



```text

push\_front()

push\_back()



pop\_front()

pop\_back()



front()

back()



insert()

erase()



begin()

end()

```



Vector와 비슷한 사용법을 가지면서도 앞쪽 데이터의 삽입과 삭제를 직접 지원한다는 차이를 확인했습니다.



\---



\# 🔗 03. List



`std::list`를 통해 \*\*노드 기반 연결 리스트 컨테이너\*\*의 기본적인 사용 방법을 학습했습니다.



```cpp

list<string> lt;



lt.push\_back("a");

lt.push\_back("b");

lt.push\_front("c");

```



List에서 제공하는 다음과 같은 멤버 함수도 실습했습니다.



```text

push\_front()

push\_back()



pop\_front()

pop\_back()



remove()

unique()



sort()

reverse()



merge()

splice()

```



특히 `unique()`를 이용한 연속 중복 데이터 제거와 `sort()`를 이용한 정렬 등을 직접 확인했습니다.



```cpp

lt.unique();

lt.sort();

```



\---



\# 🔗 04. Pair



`std::pair`를 이용하여 \*\*서로 다른 두 데이터를 하나의 객체로 묶어 관리하는 방법\*\*을 학습했습니다.



```cpp

pair<int, string> p;



p.first = 1;

p.second = "Player";

```



`make\_pair()`를 이용한 생성 방법도 함께 학습했습니다.



```cpp

pair<int, string> p = make\_pair(1, "Player");

```



Pair는 이후 학습한 `map`에서 Key와 Value를 하나의 데이터 단위로 관리하는 구조와도 연결됩니다.



또한 다음과 같이 Vector 내부의 데이터 타입으로 Pair를 사용하는 방법도 실습했습니다.



```cpp

vector<pair<int, string>> v;

```



Pair 객체를 `std::sort()`로 정렬하면서 Pair에 정의되어 있는 비교 연산 방식도 확인했습니다.



\---



\# 🌳 05. Set



`std::set`을 통해 \*\*고유한 Key를 정렬된 상태로 관리하는 연관 컨테이너\*\*를 학습했습니다.



```cpp

set<int> s;



s.insert(40);

s.insert(10);

s.insert(30);

```



Set의 주요 특징:



\* Key 기반 데이터 관리

\* 동일 Key 중복 불가

\* 정렬 기준에 따라 데이터 관리

\* Iterator를 이용한 순회

\* `find()`를 이용한 검색



```cpp

set<int>::iterator iter = s.find(30);



if (iter != s.end())

{

&#x20;   cout << \*iter << endl;

}

```



\## insert 결과



Set은 중복된 Key를 허용하지 않기 때문에 `insert()` 결과를 통해 삽입 성공 여부를 확인할 수 있다는 점도 학습했습니다.



```cpp

pair<set<int>::iterator, bool> result = s.insert(10);

```



`second` 값으로 실제 삽입 성공 여부를 확인할 수 있습니다.



\---



\# 🌲 06. Multiset



`std::multiset`은 Set과 유사하지만 \*\*동일한 Key를 여러 개 저장할 수 있는 컨테이너\*\*입니다.



```cpp

multiset<int> ms;



ms.insert(11);

ms.insert(11);

ms.insert(11);

```



`count()`를 이용하여 특정 Key의 개수를 확인하는 방법을 학습했습니다.



```cpp

cout << ms.count(11);

```



\## Range Search



중복된 Key가 존재하기 때문에 다음 함수들을 이용한 범위 검색도 실습했습니다.



```text

lower\_bound()

upper\_bound()

equal\_range()

```



예를 들어 특정 Key의 범위를 다음과 같이 구할 수 있습니다.



```cpp

auto start = ms.lower\_bound(11);

auto end = ms.upper\_bound(11);

```



또는 `equal\_range()`를 이용하여 두 Iterator를 Pair로 받을 수 있습니다.



```cpp

auto range = ms.equal\_range(11);



for (auto iter = range.first; iter != range.second; ++iter)

{

&#x20;   cout << \*iter << endl;

}

```



\---



\# 🗺 07. Map



`std::map`을 이용하여 \*\*Key와 Value를 하나의 Pair로 관리하는 자료구조\*\*를 학습했습니다.



```cpp

map<int, string> m;



m.insert(pair<int, string>(1, "Sword"));

m.insert(pair<int, string>(2, "Shield"));

```



Map의 데이터는 다음과 같은 형태로 구성됩니다.



```text

Key ───── Value



1   ───── "Sword"

2   ───── "Shield"

3   ───── "Potion"

```



Iterator를 이용하면 다음과 같이 Key와 Value에 각각 접근할 수 있습니다.



```cpp

for (auto iter = m.begin(); iter != m.end(); ++iter)

{

&#x20;   cout << iter->first;

&#x20;   cout << iter->second;

}

```



\## operator\[]



Map에서는 `operator\[]`를 이용해 Key를 기반으로 데이터에 접근하거나 값을 변경하는 방법도 학습했습니다.



```cpp

m\[11] = 111;



m\[11] = 999;

```



이를 통해 Key를 이용하여 Value를 관리하는 자료구조의 기본적인 사용 방식을 익혔습니다.



\---



\# 🗺 08. Multimap



`std::multimap`은 Map과 동일하게 \*\*Key-Value 형태의 데이터를 저장하면서 동일한 Key의 중복을 허용하는 컨테이너\*\*입니다.



```cpp

multimap<int, string> mm;



mm.insert(pair<int, string>(40, "Ubuntu"));

mm.insert(pair<int, string>(40, "CentOS"));

mm.insert(pair<int, string>(40, "Windows"));

```



Map과 달리 하나의 Key가 여러 Value와 연결될 수 있기 때문에 `operator\[]`를 통한 접근은 지원하지 않습니다.



중복 Key의 데이터를 찾기 위해 다음 함수를 사용했습니다.



```text

count()

lower\_bound()

upper\_bound()

equal\_range()

```



예를 들어 Key가 `40`인 모든 데이터를 다음과 같이 순회할 수 있습니다.



```cpp

for (

&#x20;   auto iter = mm.lower\_bound(40);

&#x20;   iter != mm.upper\_bound(40);

&#x20;   ++iter

)

{

&#x20;   cout << iter->first << " : "

&#x20;        << iter->second << endl;

}

```



\---



\# 📚 09. Stack



`std::stack`을 이용하여 \*\*LIFO(Last In, First Out)\*\* 방식의 자료구조를 학습했습니다.



```text

&#x20;      POP

&#x20;       ↑

&#x20;   ┌───────┐

&#x20;   │   50  │ ← TOP

&#x20;   ├───────┤

&#x20;   │   40  │

&#x20;   ├───────┤

&#x20;   │   30  │

&#x20;   ├───────┤

&#x20;   │   20  │

&#x20;   ├───────┤

&#x20;   │   10  │

&#x20;   └───────┘

&#x20;       ↑

&#x20;      PUSH

```



주요 함수:



```cpp

stack<int> st;



st.push(10);

st.push(20);



st.top();

st.pop();



st.size();

st.empty();

```



Stack은 직접 데이터를 저장하는 독립적인 컨테이너라기보다 다른 컨테이너를 기반으로 제한된 인터페이스를 제공하는 \*\*Container Adapter\*\*라는 점도 학습했습니다.



\---



\## 🧪 Stack 활용 - 괄호 검사



Stack의 LIFO 특성을 활용하여 입력된 괄호의 짝이 올바른지 검사하는 간단한 예제를 구현했습니다.



검사 대상:



```text

()

{}

\[]

```



여는 괄호를 Stack에 저장하고 닫는 괄호가 들어왔을 때 `top()`과 비교하여 올바른 쌍이면 `pop()`하는 방식으로 구현했습니다.



```text

입력

&#x20;↓

여는 괄호?

&#x20;├─ YES → push()

&#x20;│

&#x20;└─ NO

&#x20;    ↓

&#x20;  top()과 짝 비교

&#x20;    │

&#x20;    ├─ 일치 → pop()

&#x20;    └─ 불일치 → Error

```



이를 통해 단순히 Stack의 멤버 함수를 사용하는 것을 넘어 \*\*자료구조의 특성을 문제 해결에 활용하는 기본적인 방법\*\*을 실습했습니다.



\---



\# ⚖️ Container 비교



| Container  | 구조/분류       |    중복 | 주요 특징        |

| ---------- | ----------- | ----: | ------------ |

| `vector`   | Sequence    |     O | 동적 배열        |

| `deque`    | Sequence    |     O | 앞/뒤 삽입 및 삭제  |

| `list`     | Sequence    |     O | 노드 기반 연결 리스트 |

| `set`      | Associative |     X | Unique Key   |

| `multiset` | Associative |     O | 중복 Key       |

| `map`      | Associative | Key X | Key-Value    |

| `multimap` | Associative | Key O | 중복 Key-Value |

| `stack`    | Adapter     |     O | LIFO         |



\---



\# 🧠 학습 흐름



```text

C++ STL

│

├─ Sequence Container

│   │

│   ├─ vector

│   │    └─ Dynamic Array

│   │

│   ├─ deque

│   │    └─ Front / Back

│   │

│   └─ list

│        └─ Linked List

│

├─ Utility

│   └─ pair

│        └─ Two Values

│

├─ Associative Container

│   │

│   ├─ set

│   │    └─ Unique Key

│   │

│   ├─ multiset

│   │    └─ Duplicate Key

│   │

│   ├─ map

│   │    └─ Key + Value

│   │

│   └─ multimap

│        └─ Duplicate Key + Value

│

└─ Container Adapter

&#x20;   └─ stack

&#x20;        └─ LIFO

```



\---



\# 📁 File Structure



```text

CPP(STL)/

├─ 1\_STL\_Vector.cpp

├─ 2\_STL\_Deque.cpp

├─ 3\_STL\_List.cpp

├─ 4\_STL\_Pair클래스.cpp

├─ 5\_STL\_셋.cpp

├─ 6\_STL\_멀티셋.cpp

├─ 7\_STL\_맵.cpp

├─ 8\_STL\_멀티맵.cpp

└─ 9\_STL\_스택.cpp

```



\---



\# 🛠 Development Environment



\* \*\*Language\*\* : C++

\* \*\*IDE\*\* : Visual Studio

\* \*\*Platform\*\* : Windows

\* \*\*Library\*\* : C++ Standard Template Library (STL)

\* \*\*Type\*\* : Console Application



\---



\# 🎯 학습 목표



C++ 표준 라이브러리에서 제공하는 주요 STL 컨테이너의 \*\*데이터 저장 방식과 사용 방법의 차이를 이해하고, 상황에 따라 적절한 자료구조를 선택하기 위한 기초를 학습하는 것\*\*을 목표로 했습니다.



주요 학습 내용은 다음과 같습니다.



\* STL Container의 기본 구조

\* Iterator를 이용한 데이터 순회

\* Sequence Container의 특징

\* Associative Container의 특징

\* Key와 Value를 이용한 데이터 관리

\* Unique Key와 Duplicate Key의 차이

\* `pair`를 이용한 데이터 조합

\* `lower\_bound()` / `upper\_bound()` / `equal\_range()`를 이용한 범위 탐색

\* Stack의 LIFO 구조

\* 자료구조를 이용한 간단한 문제 해결



이를 통해 C++에서 데이터를 단순 배열로만 관리하는 것을 넘어 \*\*데이터의 특성과 사용 목적에 맞는 STL 자료구조를 선택하고 활용하는 기본적인 방법\*\*을 학습했습니다.

## 소스 찾아보기

- 전체 예제 [CPP(STL)](CPP%28STL%29/CPP%28STL%29/) (.cpp 12개)
- 대표 예제 [2-1_링크드리스트.cpp](CPP%28STL%29/CPP%28STL%29/2-1_%EB%A7%81%ED%81%AC%EB%93%9C%EB%A6%AC%EC%8A%A4%ED%8A%B8.cpp) · [3_STL_리스트.cpp](CPP%28STL%29/CPP%28STL%29/3_STL_%EB%A6%AC%EC%8A%A4%ED%8A%B8.cpp) · [7_STL_맵.cpp](CPP%28STL%29/CPP%28STL%29/7_STL_%EB%A7%B5.cpp)
- 학습 흐름 [연간 목차](../README.md) · [11월](../11/README.md)
