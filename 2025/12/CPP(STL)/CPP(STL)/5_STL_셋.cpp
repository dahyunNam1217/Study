/*
// set container

연관 컨테이너. set, multiset, map, mutlimap

연관 컨테이너의 특징
1. 노드 기반 컨테이너.
2. 균형 이진 트리로 구현.
3. 멤버 번수, 생성자 등이 99% 같다.

Key 가 불리는 원소들의 집합으로 이루어진 컨테이너 이다. (원소 = key)

!!!! key 값은 중복이 허용되지 않습니다.

원소가 insert 멤버함수에 의해 삽입이 되면, 원소는 자동으로 정렬 됩니다.!!

디폴트 정렬 기준은 오름차순(less) 입니다.
*/

/*
// ==========================================================================
// set의 사용 (거의 모든 STL과 비슷...?)
#include <set> // 헤더 파일을 추가

// set 선언
set<[data type]>[변수 이름];

ex > set<int> s1;
ex2 > set< pair<int, string> > s2;

// 생성자와 연산자

set<int> s;
- 비어있는 set를 생성.

set<int> s(pred);
- pred를 통해 정렬 기준을 세운다.

set<int> s2(s1);
-s2는 s1을 복사해서 생성됩니다.

// 비교 가능
set<int> s1;
set<int> s2;
-연산자로 대소 비교 가능. "==", "!=", ">", "<", ">=", "<="
*/

/*
// ==========================================================================
// set의 멤버 함수 (거의 모든 STL과 비슷..??)

#include <iostream>
#include <set>
using namespace std;

int main()
{
	int idx = 0, k = 0;	// sample

	set<int> s;			//	기본

	set<int>::iterator iter, start, end;	//	반복자 3개 선언

	s.begin();			//	첫번째 원소를 가리킵니다. (iterator 와 사용)

	s.end();			//	마지막 "다음"을 가리킵니다. (iterator 와 사용)

	s.rbegin();			//	reverse begin (꺼꾸로 해서 첫번째의 원소를 가리킨다). (iterator 와 사용)

	s.rend();			//	reverse end   (꺼꾸로 해서 마지막의 다음을 가리킨다). (iterator 와 사용)


	// 데이터 처리

	s.clear();			//	모든 원소를 제거합니다.

	s.count(k);			//	원소 k의 갯수를 반환합니다.
						//	set 에서는 0,1 만 반환. -> multiset 에서 중복 키 값이 가능하기때문에 사용.

	s.empty();			//	set s 가 비어있으면 리턴 true;

	s.insert(k);		//	원소 k를 삽입합니다.
						//	삽입시에 자동으로 정렬된 위치에 삽입됩니다.
						//	삽입이 성공&실패에 대한 리턴 여부. 리턴값 (pair<iterator, bool>)으로 나오게 됨.
						//	pair<iterator, bool> 에서 pair.first 는 삽입한 원소를 가리키는 반복자 이고,
						//	pair.second 는 성공(true), 실패(false)를 나타낸다.

	s.insert(iter, k);	//	iter가 가리키는 위치에 원소 k의 값을 삽입 합니다.

	s.erase(iter);		//	iter 가 가리키는 원소를 제거합니다.
						//	삭제한 원소를 가리키는 iterator를 반환합니다.

	s.erase(start, end);//	[start, end) 범위의 원소를 모두 제거한다.


	s.find(k);			//	원소 k를 가리키는 반복자를 반환합니다.
						//	원소 k가 없다면, s.end() 와 같은 반복자를 반환합니다.


	set<int> s1;		//	설명을 위해
	set<int> s2;		//	생성
	set<int>::iterator iter2;

	s2.swap(s1);		//	s1과 s2의 원소를 바꿔줍니다.


	// 원소가 여러개라는 상황(multiset)
	s.upper_bound(k);	//	끝나는 구간의 반복자.
	s.lower_bound(k);	//	시작 구간의 반복자.
	s.equal_range(k);	//	시작하는 구간과 끝나는 구간의 반복자 pair 객체를 반환합니다.
						//	upper_bound(k) + lower_bound(k) 가 합쳐진 멤버 변수.

	s.value_comp();
	s.key_comp();		//	정렬 기준 조건자를 반환합니다. set 컨테이너에서는 두개의 함수 반환형이 같습니다.

	s.size();			//	원소의 갯수를 리턴한다.

	s.max_size();		//	최대 사이즈(남은 메모리 크기)를 반환합니다.	

	return 0;
}
*/

/*
//--------------------------------------------------
// insert(), insert(중복), find(존재), find(존재안함)

#include <iostream>
#include <set>
using namespace std;

int main()
{
	set<int> s;

	s.insert(40);
	s.insert(10);
	s.insert(80);
	s.insert(30);
	s.insert(70);
	s.insert(60);
	s.insert(20);
	s.insert(50);

	set<int>::iterator iter;

	// 데이터 확인.
	for (iter = s.begin(); iter != s.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 중복값 넣어보기.
	s.insert(20);

	// 데이터 확인.
	for (iter = s.begin(); iter != s.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 존재하는 원소 찾기
	iter = s.find(30);

	if (iter != s.end())
	{
		cout << *iter << " : 존재" << endl;
	}
	else
	{
		cout << " 존재하지 않음." << endl;
	}

	// 존재하지 않는 원소 찾기
	iter = s.find(333);

	if (iter != s.end())
	{
		cout << *iter << " : 존재" << endl;
	}
	else
	{
		cout << " 존재하지 않음." << endl;
	}

	return 0;
}
*/