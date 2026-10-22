/*
// multiset container

set과 구별되는 multiset의 가장 큰 특징은 key 값이 중복된다는 것입니다.

ex > 인벤토리..  (pair 처리)
1. 소 HP 포션
2. 중 HP 포션
3. 대 HP 포션

나머지 연산자, 생성자, 멤버 함수는 동일 합니다. (set container 와 동일)

// 특징
set container 와 같이 key 값을 사용합니다.
set container 와 달리 중복된 key 값을 저장할 수 있습니다.
원소를 삽입하면 자동으로 정렬이 됩니다.

// multiset 사용법

<set> 헤더파일 ? (<multiset> 아닙니다.!!)

ex1 > multiset<int> ms;
ex1 > multiset< vector<int> > ms;

// multiset 의 생성자와 연산자

set 과 동일.

// multiset 의 멤버 변수

set 과 동일.

// 다른 부분?

ms.insert(k);	시에, set 에서는 insert의 리턴값이 pair 객체로 왔지만

multiset 에서는 중복이 가능하므로,
insert 의 return 값이 삽입한 원소 K의 위치를 가리키는 반복자 입니다.

set 에서는 의미없게 사용되던
s.upper_bound(k), s.lower_bound(k), s.equal_range(k) 멤버함수가
multiset 에서는 좀 더 유용하게 사용됩니다.
*/

/*
////////////////////////////////////////////////////// 
// insert, count

#include <iostream>
#include <set>
using namespace std;

int main()
{
	multiset<int> ms;

	ms.insert(9);
	ms.insert(13);
	ms.insert(5);
	ms.insert(7);
	ms.insert(3);
	ms.insert(1);
	ms.insert(11);
	ms.insert(15);

	multiset<int>::iterator iter;

	// 데이터 확인.
	for (iter = ms.begin(); iter != ms.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 원소 확인
	cout << "ms.count(11) : " << ms.count(11) << endl << endl;

	ms.insert(3);
	ms.insert(11);
	ms.insert(11);

	// 데이터 확인.
	for (iter = ms.begin(); iter != ms.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 원소 확인
	cout << "ms.count(11) : " << ms.count(11) << endl << endl;

	return 0;
}
*/

/*
////////////////////////////////////////////////////// 
// upper_bound, lower_bound

#include <iostream>
#include <set>
using namespace std;

int main()
{
	multiset<int> ms;

	ms.insert(9);
	ms.insert(13);
	ms.insert(5);
	ms.insert(7);
	ms.insert(3);
	ms.insert(1);
	ms.insert(11);
	ms.insert(15);
	ms.insert(3);
	ms.insert(11);
	ms.insert(11);

	multiset<int>::iterator iter;

	// 데이터 확인.
	for (iter = ms.begin(); iter != ms.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 원소 확인
	cout << "ms.count(11) : " << ms.count(11) << endl << endl;


	// 이해를 돕기위해서 추가!!
	multiset<int>::iterator start, end;

	// key 값 11이 처음나온 부분 [폐구간]
	start = ms.lower_bound(11);
	cout << "ms.lower_bound(11) : " << *start << endl;

	// key 값 11이 마지막 부분의 다음 (개구간)
	end = ms.upper_bound(11);
	cout << "ms.upper_bound(11) : " << *end << endl;

	// 같은 키 값(11)을 가진 부분만 출력 (영역 부분)
	for (start; start != end; start++)
	{
		cout << *start << " / ";
	}
	cout << endl << endl;

	return 0;
}
*/

/*
////////////////////////////////////////////////////// 
// equal_range (pair)

// first 는 lower_bound(), second 는  upper_bound() 와 같이 동작한다고 생각하면 됨.

#include <iostream>
#include <set>
using namespace std;

int main()
{
	multiset<int> ms;

	ms.insert(9);
	ms.insert(13);
	ms.insert(5);
	ms.insert(11);
	ms.insert(7);
	ms.insert(11);
	ms.insert(3);
	ms.insert(1);
	ms.insert(11);
	ms.insert(15);
	ms.insert(3);
	ms.insert(11);
	ms.insert(11);

	multiset<int>::iterator iter;

	// 데이터 확인.
	for (iter = ms.begin(); iter != ms.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 원소 확인
	cout << "ms.count(11) : " << ms.count(11) << endl << endl;

	// pair<iter, iter> 를 통해 key = 11의 equal_range() 값을 받는다.

	//pair< multiset<int>::iterator, multiset<int>::iterator > equal_pair;
	//equal_pair = ms.equal_range(11);

	pair< multiset<int>::iterator, multiset<int>::iterator > equal_pair = ms.equal_range(11);

	// 확인
	for (iter = equal_pair.first; iter != equal_pair.second; iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;


	return 0;
}
*/