/*
// 클래스 (Class)

C   언어에서는 구조체 - 객체
C++ 언어에서는 클래스 - 객체

객체 지향 프로그래밍 (OOP)  Object Orinted Programming

- 클래스의 멤버변수를 프로퍼티(property), 멤버 함수를 메소트(method)

1. 추상화(abstraction)
2. 캡슐화(encapsulation)
3. 정보 은닉(data hiding)
4. 상속성(inheritance)
5. 다형성(polymorphism)

객체(object)
- 고양이 (cat)

멤버 변수(member variable)
 - cat.name = "나비";
 - cat.family = "코리안숏헤어";
 - cat.age = 1;

 멤버 함수 (member function)
 - cat.sound();
 - cat.eat();
 - cat.sleep();
 - cat.play();


 고양이 클래스 => 고양이 설명서.
 고양이 클래스로 고양이를 만듦 => 고양이 no1,  고양이 no2  ==> 인스턴스!!

<<< 인스턴스(instance) : 메모리에 대입된 객체!!! >>>

붕어빵 클래스
 - 팥 속(앙코)
 - 크림 (크림)

붕어빵을 찍어냄 -> 팥 붕어빵, 크림 붕어빵 -> 인스턴스!!!
*/

/*
// 클래스 (Class) 형식

class 클래스명
{
	// 멤버 변수(상태, data)

	// 멤버 함수(행동, funtion)..

	// 접근제어 지시자 (보안등급?)
private:	//  개인적인
public:		//	공개적인
protected:	//	가족끼리만
};

*/

/*
#include <iostream>
using namespace std;

class Book
{
private:
	char title[30];
	char author[30];
	int price;
public:
	void move(int num) 
	{ 	};

	void name()
	{
		cout << title << endl;
	}
};

int main()
{
	Book book01;

	book01.name();

	return 0;
}
*/

/*
// 멤버 함수의 정의

#include <iostream>
using namespace std;

class Book
{
private:
	char title[30];
	char author[30];
	int price;
public:
	void move(int num)	{	};

	//void name()	{
	//	cout << title << endl;
	//	cout << author << endl;
	//	cout << price << author  << endl;
	//	cout << title << endl;
	//	cout << title << endl;
	//	cout << title << endl;
	//	cout << title << endl;
	//	cout << title << endl;
	//}
	
	void name();	// 선언!!
};

void Book::name()	// 구현!!
{
	cout << title << endl;
	cout << author << endl;
	cout << price << author  << endl;
	cout << title << endl;
	cout << title << endl;
	cout << title << endl;
	cout << title << endl;
	cout << title << endl;
}

int main()
{
	Book book01;

	book01.name();

	return 0;
}
*/

//-----------------------------------------------------------
// .h / .cpp 분리...

/*

#include "17_클래스.h"

int main()
{
	CBook book01;

	CBook book02(9999);

	//book01.name();
	//book01.price2 = 1000;	//	천원 입력 가능!! public:

	book01.PricePrint();

	book01.setPrice(3000);

	book01.PricePrint();

	book02.PricePrint();

	return 0;
}

void CBook::name()
{
	cout << title << endl;
	cout << author << endl;
	cout << price << author << endl;
}

CBook::CBook()
{
	cout << "생성자 호출!!" << endl;
	price = 0;
}

CBook::CBook(int reset)
{
	cout << "생성자 호출2!!" << endl;
	price = reset;
}

CBook::~CBook()
{
	cout << "소멸자 호출!!" << endl;
}

*/