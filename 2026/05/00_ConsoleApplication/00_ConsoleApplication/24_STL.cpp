/*

// STL (STL: Standard Template Library)

//---------------------------------------------
1)  STL

표준 C++ 라이브러리(Standard Template Library)
프로그램에 필요한 자료구조와 알고리즘을 template 로 제공하는 라이브러리.

//---------------------------------------------
2) STL 의 구성요소.

Container
- 객체를 저장하는 객체.자료구조, 클래스 템플릿으로 구현되어 있습니다.

sequence container 종류(순서) : array, vector, list, deque
associative container 종류(연관) : set, multiset, map, multimap

Iterator(반복자)
- 포인터와 같은 개념으로 컨체이너의 원소를 가리키고, 가리키는 원소에 접근하여 다음 원소를 가리키는 기능.순회.

Algorithm
- 정렬, 삭제, 검색, 연산 등을 해결하는 일반적인 방법을 제공하는 함수 템플릿.

Function Object
- 함수처럼 동작하는 객체, operator() 연산자를 오버로딩한 객체.
- 컨테이너와 알고리즘 등에 클라이언트 정책을 반영하게 한다.

Container Adeptor
- 구성요소의 인터페이스를 변경해 새로운 인터페이스를 갖는 구성요소로 변경.

stack, queue, priority_queue : Container Adeptor를 이용해서 변경.

Allocator
- 컨테이너의 메모리의 할당 정책, 캡슐화한 클래스 객체.


//---------------------------------------------
3) vector의 멤버 함수 (거의 모든 STL과 비슷..??)

#include <vector>
using namespace std;

int main()
{
	int idx = 0;		// sample

	vector<int> v;		//	기본

	v.assign(5, 2);		//	2의 값으로 5개의 원소 할당.

	v.at(idx);			//	idx 번째 원소를 참조합니다. 범위 점검이 된다!! (idx) = 7, 범위를 벗어남을 점검해준다. 안전하다.

	v[idx];				//	idx 번째 원소를 참조합니다. v.at(idx) 보다 속도가 빠름! 범위 점검이 안된다!! = 배열

	v.front();			//	첫번째 원소를 참조합니다.

	v.back();			//	마지막 원소를 참조합니다.

	v.clear();			//	모든 원소를 제거합니다.?? 원소만 제거되고 메모리는 남아 있습니다.
	//	size 만 줄어들고, capacity 는 그대로 남아있음.

	v.push_back(7);		//	마지막 원소 뒤에 원소 7을 삽입합니다.

	v.pop_back();		//	마지막 원소를 제거한다.

	v.begin();			//	첫번째 원소를 가리킵니다. (iterator 와 사용)

	v.end();			//	마지막 "다음"을 가리킵니다. (iterator 와 사용)

	v.rbegin();			//	reverse begin (꺼꾸로 해서 첫번째의 원소를 가리킨다). (iterator 와 사용)

	v.rend();			//	reverse end   (꺼꾸로 해서 마지막의 다음을 가리킨다). (iterator 와 사용)

	v.reserve(n);		//	n개의 원소를 저장할 위치를 예약합니다.(미리 동적 할당해 놓습니다)

	v.resize(n);		//	크기를 n으로 변경한다. 커진 경우에는 default 값인 0으로 초기화 한다.

	v.resize(n, 3);		//	크기를 n으로 변경한다. 커진 경우에는 3으로 초기화 한다.

	v.size();			//	원소의 갯수를 리턴한다.

	v.capacity();		//	할당된 공간의 크기를 리턴한다.(아래서 설명)


	vector<int> v1;		//	설명을 위한..
	vector<int> v2;		//	생성..

	v2.swap(v1);		//	v1 과 v2의 원소와 capacity를 바꿔줍니다.(모든걸 수왑해줌)
	//	v1 의 capacity를 없앨때 사용하기도 합니다.
	//	(= 할당한 메모리를 프로그램이 끝나기도 전에 없애고 싶을때..)

	v.insert(2, 3, 4);	//	2번째 위치에 3개의 4값을 삽입합니다.(뒤셋놈들은 뒤로 밀림)

	v.insert(2, 3);		//	2번째 위치에 3의 값을 입력 합니다.
	//	삽입한 곳의 iterator를 반환 합니다.

	v.erase(iter);		//	iter 가 가리키는 원소를 제거합니다.
	//	size만 줄어들고, capacity는 그대로 남음.

	v.empty();			//	vector가 비었으면 리턴 true.
	//	비어있다의 기준은 size가 0이라는 것이지, capacity와는 상관이 없음.	

	return 0;
}

*/

/*
#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <set>
#include <map>

#include <string>

using namespace std;

int main()
{
	// 1) 데이터자료형 선언
	vector <int> v;  // 자동 메모리 할당!! 삭제도 자동!!

	// 2) 데이터 가공(삽입)
	v.push_back(100);
	v.push_back(90);
	v.push_back(1);
	v.push_back(1656);
	v.push_back(11);
	v.push_back(777);

	for (int i = 0; i < v.size(); i++)
	{
		cout << v.at(i) << ",";
	}
	cout << endl << endl;

	// 배열 [] 지원
	for (int i = 0; i < v.size(); i++)
	{
		cout << v[i] << ",";
	}
	cout << endl << endl;


	// 3) 출력 or 데이터 검색
	vector<int>::iterator iter;

	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << ",";
	}
	cout << endl << endl;

	v.pop_back();
	v.pop_back();
	v.pop_back();

	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << ",";
	}
	cout << endl << endl;

	return 0;
}
*/


// TEXT 저장!!  (C++ string)

/*
char name[10];
char* cString;

vector<char> vc;		//	1바이트 콜!! 2바이트 는?

//#include <string>		//	?? 포함 안해도 사용 가능!! // 기본!!

std::string;			//	?? 
*/

#include <iostream>
#include <string>
using namespace std;

int main()
{
	//string str;
	//std::string;		// ?? 기본으로 있음.

	string str1 = "abcdefg한글1";

	string str2("abcdefg한글2");

	// 길이
	str1.length();

	// 사이즈
	str1.size();

	// 찾기
	str1.find("문자열");

	// 비교
	str1 == str2;

	// 비교2
	str1.compare(str2);

	// 병합
	string str3;

	str3 = str1 + str2;		// "abcdefg한글1abcdefg한글2"

	str1 += str2;

	// 대입
	str1 = str2;

	return 0;
}