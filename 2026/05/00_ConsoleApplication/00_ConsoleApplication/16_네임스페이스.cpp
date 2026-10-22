/*

파일 나누기

C   언어 :  헤더파일 (파일이름.h)    소스파일 (파일이름.c)

C++ 언어 :  헤더파일 (파일이름.hpp)    소스파일 (파일이름.cpp)

			헤더파일 (파일이름.h)	     소스파일 (파일이름.cpp)  <==   현재 표준 (유저)

			헤더파일 (파일이름)	     소스파일 (파일이름.cpp)  <==   라이브러리 표준


			헤더파일 (정의)			 소스파일 (구현)


// C++ 개요

//기존의 C언어에 여러가지 기능을 추가하여 개선한 프로그래밍 언어입니다.

//객체 지향 프로그래밍 언어.


// C

#include <stdio.h>
void main()
{
	printf("%d 의 값은 %s가 가지고 있는 %d의 이자를 낸다 \n", num01, str01, num02);
}

// C++
#include <iostream>
using namespace std;

int main()
{
	cout << num01 << "의 값은" << str01 << "가 가지고 있는" << num02 << "의 이자를 낸다" << endl;
	cin >> num01;

	return 0;
}
*/

/*
// C++ 기본

#include <iostream>

int main()
{
	std::cout << "글자를 출력한다" << std::endl;

	return 0;
}
*/

/*
// 네임 스페이스 (namespace)

C++ 에서 변수,함수,구조체,클래스 등을 구분하기 위해서 이름으로 구분되는 식별자.(identifier)
-> 이름 충돌 문제를 해결하려고 만든것.
*/

/*
#include <iostream>

// a 팀
void nameCout_a()
{
	std::cout << " a 팀 작업 입니다.\n";
}

// b 팀
void nameCout_b()
{
	std::cout << " b 팀 작업 입니다.\n";
}

int main()
{
	nameCout_a();	// a팀 작업물

	nameCout_b();	// b팀 작업물

	return 0;
}
*/

/*
// 공동 작업.(네임 스페이스로 접근)

#include <iostream>

// a 팀
namespace kang
{
	void nameCout()
	{
		std::cout << " a 팀 작업 입니다.\n";
	}

	void nameCin() {}
	int num;
	char chr;
}

// b 팀
namespace kim
{
	void nameCout()
	{
		std::cout << " b 팀 작업 입니다.\n";
	}
}

int main()
{
	kang::nameCout();	// a팀 작업물

	kim::nameCout();	// b팀 작업물

	kang::chr = 'a';
	kang::nameCin();
	kang::nameCout();
	kang::num = 10;

	return 0;
}
*/


/*
//------------------------
// using 지시자(directive)

//using namespace 네임스페이스이름; --> 자동으로 속함.

#include <iostream>

// a 팀
namespace kang
{
	void nameCout()
	{
		std::cout << " a 팀 작업 입니다.\n";
	}

	void nameCin() {}
	int num;
	char chr;
}

// b 팀
namespace kim
{
	void nameCout()
	{
		std::cout << " b 팀 작업 입니다.\n";
	}
}

using namespace kang;

int main()
{
	//kang::nameCout();	// a팀 작업물
	nameCout();

	kim::nameCout();	// b팀 작업물

	//kang::chr = 'a';
	//kang::nameCin();
	//kang::nameCout();
	//kang::num = 10;
	chr = 'a';
	nameCin();
	nameCout();
	num = 10;

	return 0;
}


//------------------------
// using 선언(declaration)

단하나의 이름만 범위 지정 연산자를 사용하지 않고 쓸수 있게 해준다.

using 네임스페이스이름::이름;
using kang::nameCout;

*/