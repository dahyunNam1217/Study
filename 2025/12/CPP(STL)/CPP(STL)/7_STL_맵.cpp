/*
// map container

key 와 value 가 쌍으로 저장되는 방식!! map!!

std::vector, std::map 을 가장 많이 사용합니다.

Map = map은 key와 value로 이루어져 있으며, 이는 pair 객체 형태로 저장됩니다.

Unique Key - key는 고유한 값이므로 중복이 불가능 합니다. (중복은 multimap 에서..)

Ordered - map도 set과 마찬가지로 삽입이 되면서 자동으로 정렬이 됩니다.

Allocator - 저장공간의 필요에 따라서 allocator 객체를 사용합니다.(동적할당 합니다)


////////////////////////////////////////////////
// map 사용법

<map> 헤더파일

ex1) map<int, int> m1;
ex2) map<string, int > m2;
ex3) map<int, string > m3;

// map 에 삽입을 하기위한 insert는 pair 객체를 인자로 받아야 합니다.
// (key, value 는 쌍을 이루기 때문)

ex) m.insert(pair<int,int>(10,20));
ex) m.insert(pair<string, int>("name", 20));


////////////////////////////////////////////////
// 생성자와 연산자

map<int, int> m;
-기본 선언 방법

map<int, int> m(pred);
-pred를 통해 정렬 기준을 세운다.

map<int,int> m2(m1);
-m2는 m1을 복사해서 생성됩니다.

// 비교 가능
map<int,int> m1;
map<int,int> m2;
-연산자로 대소 비교 가능. "==", "!=", ">", "<", ">=", "<="

// 배열 사용 가능!!!! 두둥!!
m[key] = val; 을 통해서 원소(key, value)를 추가 또는 수정이 가능합니다.

////////////////////////////////////////////////
// map의 멤버함수

set을 참조.

m.insert(k);		//	k는 pair 객체 입니다.

m.upper_bound(k);	//	multimap 에서 예제.
m.lower_bound(k);	//	multimap 에서 예제.
m.equal_range(k);	//	multimap 에서 예제.
*/

/*
//-----------------------------------------------------------------------
// 기본 insert, 순회 접근 방법

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main()
{
	map<int, string> m;

	m.insert(pair<int, string>(40, "aaa"));
	m.insert(pair<int, string>(35, "bbb"));
	m.insert(pair<int, string>(10, "ccc"));
	m.insert(pair<int, string>(90, "ddd"));
	m.insert(pair<int, string>(65, "eee"));
	m.insert(pair<int, string>(20, "fff"));
	m.insert(pair<int, string>(50, "ggg"));

	map<int, string>::iterator iter;

	// 접근방법 1
	for (iter = m.begin(); iter != m.end(); iter++)
	{
		cout << "[ " << (*iter).first << " , " << (*iter).second << " ] ";
	}
	cout << endl << endl;

	// 접근방법 2
	for (iter = m.begin(); iter != m.end(); iter++)
	{
		cout << "[ " << iter->first << " , " << iter->second << " ] ";
	}
	cout << endl << endl;

	return 0;
}
*/

/*
//-----------------------------------------------------------------------
// operator [] 연산자 사용법

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main()
{
	map<int, int> m;

	m[9]  = 109;
	m[3]  = 103;
	m[13] = 113;
	m[15] = 115;
	m[1]  = 101;
	m[7]  = 107;
	m[5]  = 105;
	m[11] = 111;

	map<int, int>::iterator iter;

	// 확인
	for (iter = m.begin(); iter != m.end(); iter++)
	{
		cout << "[ " << iter->first << " , " << iter->second << " ] ";
	}
	cout << endl << endl;

	// 수정
	m[11] = 999;
	m[1]  = 888;

	// 확인
	for (iter = m.begin(); iter != m.end(); iter++)
	{
		cout << "[ " << iter->first << " , " << iter->second << " ] ";
	}
	cout << endl << endl;

	// 사이즈 출력
	cout << "size : " << m.size() << endl;

	return 0;
}
*/