/*
vector container !!

1. vector 컨테이너는 자동으로 메모리가 할당되는 배열!!! (두둥!! 중요!!)
2. template 를 사용하기 때문에 데이터 타입을 마음대로!! 넣을 수 있습니다!!!
3. 스택과 비슷한 느낌.
4. 중간에 값을 삽입하거나 삭제할 수 있습니다!! (지원함!)
   but.배열기반이라서 삽입 삭제가 빈번히 일어나면 효율이 급감함!!!

// vector의 사용 (임의로 int 사용)
#include <vector> // 헤더 파일을 추가

// vector 선언
vector<[data type]> [변수 이름];

ex> vector<int> v;


// 생성자와 연산자

vector<int> v;
- 비어있는 vector를 생성.

vector<int> v(5);
- 기본값이 (0)으로 초기화된, 5개의 원소를 가진 v를 생성.

vector<int> v1(5,2);
- 기본값이 (2)으로 초기화된, 5개의 원소를 가진 v를 생성.

vector<int> v2(V1);
- v2는 v1을 복사해서 생성됩니다.

// 비교 가능
vector<int> v1;
vector<int> v2;
- 연산자로 대소 비교 가능. "==", "!=", ">", "<", ">=", "<="
*/

/*
// vector의 멤버 함수 (거의 모든 STL과 비슷..??)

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

//////////////////////////////////////////////////////////
// vector의 size와 capacity와의 관계 !!  (나름 중요!!!)

v.size();			//	원소의 갯수를 리턴한다.

v.capacity();		//	할당된 공간의 크기를 리턴한다.(아래서 설명)


공간 할당의 기준.  (dev c++기준)

원소 개수 1 ==> capacity 1
원소 개수 2 ==> capacity 2
원소 개수 3 ==> capacity 4
원소 개수 4 ==> capacity 4
원소 개수 5 ==> capacity 8
원소 개수 6 ==> capacity 8
원소 개수 7 ==> capacity 8
원소 개수 8 ==> capacity 8
원소 개수 9 ==> capacity 16

기존 메모리의 * 2 로 증가하게 됩니다.
pusu_back이 일어날때 마다 동적할당을 하면, 비효율적이므로 미리 정해둔 만큼 동적 할당을 하는 것입니다.
*/

/*
// vector의 size와 capacity(test)
#include <iostream>
#include <vector>
using namespace std;

int main()
{
	vector<int> v;

	cout << " [ v[i], v.size(), v.capacity() ] " << endl;

	for (int i = 0; i < 164; i++)
	{
		v.push_back(i + 1);

		cout << "[ " << v[i] << " , " << v.size() << " , " << v.capacity() << " ]" << endl;
	}

	return 0;
}
*/

/*
// 데이터 접근방식

// vector의 멤버 형식

* iterator			- 반복자 형식
* reverse_iterator	- 역반복자 형식
* value_type		- 원소의 형식
* size_type			- 원소의 개수의 형식.
*/

/*
// 접근 방법 및 출력 방법
#include <iostream>
#include <vector>
using namespace std;

int main()
{
	vector<int> v;

	v.push_back(21);
	v.push_back(31);
	v.push_back(53);
	v.push_back(64);
	v.push_back(15);

	// #1. 멤버 형식을 이용한 반복 (size_type)
	for (vector<int>::size_type i = 0; i < v.size(); i++)
	{
		cout << v.at(i) << " , ";
	}
	cout << endl;

	for (vector<int>::size_type i = 0; i < v.size(); i++)
	{
		cout << v[i] << " , ";
	}
	cout << endl << endl;


	// #2. 배열처럼 사용? (int i를 이용)
	for (int i = 0; i < v.size(); i++)
	{
		cout << v.at(i) << " , ";
	}
	cout << endl;

	for (int i = 0; i < v.size(); i++)
	{
		cout << v[i] << " , ";
	}
	cout << endl << endl;


	// (기본!!) iterator 를 이용한 반복!!
	vector<int>::iterator iter;

	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;


	return 0;
}


// TEXT 저장..   (C++ string)

char name[10];
char* cstring;

vector<char> vc;	// 1바이트 콜!! 2바이트는?

#include <string>	// ?? 없어도 사용 가능?  // 기본 !!

std::string;		// ?? 뭐지?

// 생성
string str1 = "abcdef한글1";

string str2("abcdef한글2");

// 길이
str1.length();

// 길이(&사이즈)
str1.size();

// 한글자 반환
str1.at(n);

// 문자열 찾기
str1.find("문자열");
// 찾는 문자열의 첫번째 인자 반환.
// 못 찾을때마다 string::npos 반환.

// 비교
str1 == str2;

// 비교2
str1.compare(str2);
// return 값이 0과 같으면 true.
// return 값이 0보다 작으면 str1 < str2
// return 값이 0보다 크면 str1 > str2

// 병합? 글자연결?
str1 + str2;		// "abcdef한글1abcdef한글2"

str1 += str2;

// 대입
str1 = str2;
*/

/*
//----------------------------------------
// 삽입 & 삭제
#include <iostream>
#include <vector>
#include <string>
//#include <string.h>		//	옛날꺼.. F12 참조용
using namespace std;

int main()
{
	// string name = "acbdefg...막넣어도됨!!";

	vector<string> v;

	v.push_back("aaaaa");
	v.push_back("bbbbb");
	v.push_back("ccccc");
	v.push_back("ddddd");
	v.push_back("eeeee");

	// 	v.front();	v.back();
	cout << "===================================================" << endl;
	cout << v.front() << " , " << v.back() << endl;
	cout << endl << endl;

	// 	v.pop_back();
	cout << "===================================================" << endl;

	vector<string>::iterator iter;

	// 데이터 확인.
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;

	v.pop_back();

	// 데이터 확인.
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;


	// 특정 원소 지우기!!! 	v.erase();  // 지원
	cout << "===================================================" << endl;

	// 데이터 확인.
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;

	// 특정 데이터 지우기
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		if (*iter == "ccccc")
		{
			v.erase(iter);
			break;
		}
	}

	// 데이터 확인.
	for (iter = v.begin(); iter != v.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;

	return 0;
}
*/