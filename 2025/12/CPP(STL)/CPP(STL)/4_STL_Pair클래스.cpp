/*
// pair 클래스

두 객체를 하나의 객체로 취급할수 있게 묶어주는 클래스 입니다.
STL에서 데이터 "쌍"을 표현할때 사용.

#include <utility> 에 존재.

// pair 클래스 생김새

template <class T1, class T2> struct pair;
template <typename T1, typename T2> struct pair;

T1: First
T2 : Second
로 구분합니다.

// 멤버 함수 및 간단한 사용법

pair<[type1], [type2]> p;
- 사용할 데이터 타입 1,2를 넣고 그 타입의 pair 클래스인 p를 만듭니다.

p.first  : p의 첫번째 인자를 반환해 줍니다.
p.second : p의 두번째 인자를 반환해 줍니다.

make_pair(변수1, 변수2) : 변수1 과 변수2가 들어간 pair를 만들어 줍니다.

operator로 ( "==", "!=", ">", "<", ">=", "<=" ) 가 정의되어 있어서, 사용이 가능 합니다.
*/


/*
//------------------------------------------------

// 사용 예제 (대,소 비교) = int, string인 경우.

#include <iostream>
#include <utility>
#include <string>
using namespace std;

void same(pair<int, string> a, pair<int, string> b)
{
	if (a == b)
		cout << "true" << endl;
	else
		cout << "false" << endl;
}

void comp(pair<int, string> a, pair<int, string> b)
{
	if (a < b)
		cout << "true" << endl;
	else
		cout << "false" << endl;
}

int main()
{
	pair<int, string> p1 = make_pair(1, "aaa");
	pair<int, string> p2 = make_pair(2, "bbb");
	pair<int, string> p3 = make_pair(1, "aaa");

	cout << "p1.first  : " << p1.first << endl;
	cout << "p1.second : " << p1.second << endl;

	// 같은지 비교
	cout << "p1 == p2 : ";
	same(p1, p2);

	cout << "p1 == p3 : ";
	same(p1, p3);

	cout << endl << endl;

	// 대소 비교
	cout << "p1 < p2 : ";
	comp(p1, p2);

	cout << "p1 < p3 : ";
	comp(p1, p3);

	return 0;
}
*/

/*
//--------------------------------------------------------------
// vector 컨테이너의 타입으로 pair를 사용하는 경우. + 정렬(sort)

#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <algorithm>    // sort, 최대최소값 max_element

using namespace std;

int main()
{
	vector< pair<int, string> >  v;

	v.push_back(pair<int, string>(3, "fff"));
	v.push_back(pair<int, string>(6, "ggg"));
	v.push_back(pair<int, string>(1, "kkk"));
	v.push_back(pair<int, string>(4, "aaa"));
	v.push_back(pair<int, string>(2, "bbb"));
	v.push_back(pair<int, string>(2, "ccc"));

	vector< pair<int, string> >::iterator iter;

	// 확인
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		//cout << (*iter).first << " , " << (*iter).second << endl;
		cout << iter->first << " , " << iter->second << endl;
	}
	cout << endl << endl;

	// 정렬
	sort(v.begin(), v.end());

	// 확인
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		//cout << (*iter).first << " , " << (*iter).second << endl;
		cout << iter->first << " , " << iter->second << endl;
	}
	cout << endl << endl;

	return 0;
}
*/