/*
// String 클래스, 문자열...

// 헤더 파일

#include <iostream>
#include <string>
using namespace std;

int main()
{
	int n;
	char c;

	//  생성
	string str1("이름이름");

	string str;
	str = "이름이름";

	string str2(str1);
	std::string; // => string;

	// String; // 엔진 또는 다른곳에서 지정.

	//----------------------------------------
	// 함수 설명

	// 문장 길이
	str.length();
	// 문장 길이2
	str.size();

	// 한문자 반환 받기.
	str.at(n);
	// - n번째에 있는 문자 반환. 배열처럼 생각하면 됨.
	// - str[n]; 문자열도 사용 가능.

	// 문자열 찾기
	str.find("찾고싶은문자열");
	str.find("찾고싶은문자열", 시작 위치);  // 시작 위치부터 문자열을 찾는다.
	// - 찾는 문자열의 첫번째 인자 반환.
	// - 못찾을때 string::npos 반환.

	str.front();
	// 맨 앞 인자를 반환합니다.

	str.back();
	// 맨 뒤 인자를 반환합니다.

	str.clear();
	// 스트링이 들어있는 문자열을 지우는 함수

	str.empty();
	// 스트링이 비어있는지 확인하는 함수

	str.capacity();
	// 할당된 메모리의 크기를 가져옵니다.

	str.c_str();
	//	"name"   =>  "name\0"

	str.substr(....);
	// str.substr(size_t index = 0. size_t len = npos) const;
	// index에서 부터 len 만큼 잘라서 반환하는 함수.

	str.replace(...);
	// str.replace(size_t index, size_t len, const string& str);
	// index 위치에서 len 길이까지의 범위를 매개변수로 들어온 str 전체로 대체하는 함수.

	str.compare(...);
	// str.compare(size_t index, size_t len, const string& str2);
	// compare는 같으면 0, 다르면 -1,1 입니다.
	
	str.compare(str2);
	//  리턴 값이 0  true 같다
	//  리턴 값이 0 보다 작으면 str1 < str2
	//  리턴 값이 0 보다 크면 str1 > str2

	// 비교
	str1 < str2;
	str1 > str2;	// 사전순으로 비교 가능.

	str1 == str2;
	str1 != str2;

	// 연결 (+)   <--- 요거 많이 씀!!
	str1 + str2;

	// 연결 (+=)
	str1 += str2;

	// 대입
	str1 = str2;

	//--------------------
	// 기본
	str.push_back(c);
	str.pop_back();
	str.begin();
	str.end();

	return 0;
}
*/

/*
////////////////////////////////////////////////
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string str1 = "String";
	string str2("abcdefghijkl");
	string str3(str1);

	cout << str1 << endl;
	cout << str2 << endl;
	cout << str3 << endl;

	// push_back, pop_Back
	cout << "================================================" << endl;
	str1.push_back('1');
	cout << str1 << endl;
	str1.push_back('2');
	cout << str1 << endl;
	str1.pop_back();
	cout << str1 << endl;
	str1.pop_back();
	cout << str1 << endl;

	// operator+ string
	cout << "================================================" << endl;
	cout << str1 + str2 << endl;

	str1 += str2;

	cout << str1 << endl;
	cout << str2 << endl;
	cout << str3 << endl;

	// 사이즈 체크
	cout << "================================================" << endl;
	cout << str1.size() << endl;
	cout << str1.length() << endl;
	cout << str1.capacity() << endl;

	cout << str2.size() << endl;
	cout << str2.length() << endl;
	cout << str2.capacity() << endl;

	cout << str3.size() << endl;
	cout << str3.length() << endl;
	cout << str3.capacity() << endl;

	// 클리어
	cout << "================================================" << endl;
	str1.clear();
	cout << str1.size() << endl;
	cout << str1.length() << endl;
	cout << str1.capacity() << endl;

	return 0;
}
*/

/*
////////////////////////////////////////////////
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string str1 = "String";
	string str2("abcdefghijkl");
	string str3(str1);

	cout << str1 << endl;
	cout << str2 << endl;
	cout << str3 << endl;

	// substr, replace, swap
	cout << "================================================" << endl;
	cout << str1.substr(5) << endl;
	cout << str1.substr(3,2) << endl;

	cout << "================================================" << endl;
	cout << str1.replace(3, 2, str2) << endl;

	cout << "================================================" << endl;
	str3 = "C++ example";

	cout << str1 << endl;
	cout << str2 << endl;
	cout << str3 << endl;

	cout << "================================================" << endl;
	swap(str2, str3);

	cout << str1 << endl;
	cout << str2 << endl;
	cout << str3 << endl;

	// 검색 (find, operator[], at(), front, back
	cout << "================================================" << endl;

	str1 = "String";
	str2 = "abcdefghijkl";
	str3 = "C++ example";

	cout << str1.find("St") << endl;
	cout << str2.find("cdef") << endl;

	//if (str2.find("cdef", 5) != string::npos)		// 
	if (str2.find("cdef", 0) != string::npos)
	{
		cout << "해당 문자열을 찾았습니다." << endl;
	}
	else
	{
		cout << "해당 문자열을 찾지 못했습니다." << endl;
	}

	cout << "================================================" << endl;
	cout << str1[0] << endl;
	cout << str1[3] << endl;
	cout << str1[str1.size() - 1] << endl;  // 문장의 끝 문자 가져오기.

	cout << "================================================" << endl;
	cout << str1.at(0) << endl;
	cout << str1.at(3) << endl;
	cout << str1.at(str1.size() - 1) << endl;  // 문장의 끝 문자 가져오기.

	cout << "================================================" << endl;
	cout << str1[0] << endl;	
	cout << str1.at(0) << endl;
	cout << str1.front() << endl;				//	문장의 제일 처음 문자.

	cout << str1[str1.size() - 1] << endl;		// 문장의 끝 문자 가져오기.
	cout << str1.at(str1.size() - 1) << endl;	// 문장의 끝 문자 가져오기.
	cout << str1.back() << endl;				// 문장의 끝 문자 가져오기.

	cout << "================================================" << endl;
	str1 = "E:/(16_Time3)/C++/CPP(z_add)";		// "E:/" + "(16_Time3)" +  "/" +  "C++" + "/" + ""CPP(z_add)" string 사용단계.
	cout << str1 << endl;

	cout << " '/'시작 인덱스   : " << str1.find_first_of("/") << endl;
	cout << " '/'마지막 인덱스 : " << str1.find_last_of("/") << endl;

	return 0;
}
*/

/*
////////////////////////////////////////////////
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string str1 = "String";
	string str2("abcdefghijkl");

	cout << str1 << endl;
	cout << str2 << endl;

	// begin, end, copy, compare
	cout << "================================================" << endl;
	string::iterator iter = str1.begin();

	for (; iter != str1.end(); iter++)
	{
		cout << *iter << " , ";
	}
	cout << endl << endl;

	cout << "================================================" << endl;
	char arr[10];
	int arrLen = str1.copy(arr, 3, 2);
	// str.copy(str2, k, n);   // str의 n번째 index부터 k개의 문자열 복사.

	cout << arrLen << endl;
	cout << arr << endl;	// 문자열의 끝이 없어서 Error!!! 오동작..

	arr[arrLen] = '\0';		//	문자 끝에 추가!!
	cout << arr << endl;	//	해결!!

	cout << "================================================" << endl;
	cout << str1.compare("Stringabcdefghijkl") << endl;		// compare는 같으면 0, 다르면 -1,1 입니다.
	cout << str1.compare("String") << endl;

	str1 = "bloc";
	str2 = "blog";

	cout << str1.compare(str2) << endl;						//	다르다 -1    (사전순 앞)
	cout << str2.compare(str1) << endl;						//	다르다 1     (사전순 뒤)

	cout << str1.compare(str1) << endl;						//	같으면 0

	return 0;
}
*/