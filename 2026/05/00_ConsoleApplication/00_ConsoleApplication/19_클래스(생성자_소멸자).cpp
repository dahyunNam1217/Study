
/*
///////////////////////////////////////////////////////////////
// 생성자 / 소멸자 !!!

#include <iostream>
using namespace std;

class Book
{
private:
	char title[30];
	char author[30];
	int price;
public:
	int price2;		// 공개용.
	void move(int num) {};
	void name();	// 선언!!

	//void setPrice(int price)	// 인수 확인이 불가능
	//{
	//	price = price;
	//}

	void setPrice(int _price)	// 인수 확인이 가능!!
	{
		price = _price;
	}

	void PricePrint()
	{
		cout << "가격은 " << price << "원 입니다." << endl;
	}
};

void Book::name()	// 구현!!
{
	cout << title << endl;
	cout << author << endl;
	cout << price << author << endl;
}

int main()
{
	Book book01;

	book01.name();
	book01.price2 = 1000;	//	천원 입력 가능!! public:

	book01.PricePrint();

	book01.setPrice(3000);

	book01.PricePrint();

	return 0;
}
*/


//----------------------------------

/*
#include <iostream>
using namespace std;

class CBook
{
private:
	char title[30];
	char author[30];
	int price;
public:
	int price2;		// 공개용.
	void move(int num) {};
	void name();	// 선언!!


	CBook();			// 생성자!!! (constructor)
	CBook(int reset);	// 생성자!!! (constructor)


	//void setPrice(int price)	// 인수 확인이 불가능
	//{
	//	price = price;
	//}

	// 1. 초기화 함수.
	void setPrice(int _price)	// 인수 확인이 가능!!
	{
		price = _price;
	}

	// 2. 클래스 사용 함수.
	void PricePrint()
	{
		cout << "가격은 " << price << "원 입니다." << endl;
	}
};

void CBook::name()	// 구현!!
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
*/

/*
///////////////////////////////////
// 소멸자! (destructor)

#include <iostream>
using namespace std;

class CBook
{
private:
	char title[30];
	char author[30];
	int price;
public:
	int price2;		// 공개용.
	void move(int num) {};
	void name();	// 선언!!

	CBook();			// 생성자!!! (constructor)
	CBook(int reset);	// 생성자!!! (constructor)
	~CBook();			// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price)	{		price = _price;	}

	// 2. 클래스 사용 함수.
	void PricePrint()	{		cout << "가격은 " << price << "원 입니다." << endl;	}
};

void CBook::name()	// 구현!!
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
*/

/*
/////////////////////////////////////////////
// 생성자에서 초기화 하기

#include <iostream>
using namespace std;

class CBook
{
private:
	char* title;
	char* author;
	int price;
public:
	void move(int num) {};
	void name();	// 선언!!

	CBook();			// 생성자!!! (constructor)
	CBook(int reset);	// 생성자!!! (constructor)
	~CBook();			// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price) { price = _price; }

	// 2. 클래스 사용 함수.
	void PricePrint() { cout << "가격은 " << price << "원 입니다." << endl; }
};

void CBook::name()	// 구현!!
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
*/

/*
//--------------------------------------------------
// 복사 생성자 (copy constructor)

//CBook(const CBook&);  // 참조 방식.

//--------------------

#include <iostream>
using namespace std;

class CBook
{
private:
	char* title;
	char* author;
	int price;
public:
	void move(int num) {};
	void name();	// 선언!!

	CBook();			// 생성자!!! (constructor)
	CBook(int reset);	// 생성자!!! (constructor)
	~CBook();			// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price) { price = _price; }
	// 2. 클래스 사용 함수.
	void PricePrint() { cout << "가격은 " << price << "원 입니다." << endl; }
};

void CBook::name()	// 구현!!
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

int main()
{
	CBook book01(10000);

	CBook book02 = book01;	// 이게 되네?

	book01.PricePrint();

	book02.PricePrint();

	return 0;
}
*/

/*
// 동적으로 할당하는 경우 문제 발생!!  => 얕은 복사 (Sallow Copy) 의 문제점.

#include <iostream>
using namespace std;

class CBook
{
private:
	char* title;
	char* author;
	int price;
public:
	void move(int num) {};
	void name();	// 선언!!

	CBook();					// 생성자!!! (constructor)
	CBook(int reset);			// 생성자!!! (constructor)
	CBook(const char* pStr);	// 생성자!!! (constructor)
	~CBook();					// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price) { price = _price; }
	// 2. 클래스 사용 함수.
	void PricePrint() { cout << "가격은 " << price << "원 입니다." << endl; }
};

void CBook::name()	// 구현!!
{
	cout << title << endl;
	//cout << author << endl;
	//cout << price << author << endl;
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

CBook::CBook(const char* pStr)
{
	title = new char[strlen(pStr) + 1];		// 문장끝에 0, \n, null
	strcpy_s(title, strlen(pStr) + 1, pStr);

	cout << "생성자 호출3!!" << endl;
}

CBook::~CBook()
{
	delete[] title;
	cout << "소멸자 호출!!" << endl;
}

int main()
{
	//CBook book01(10000);
	CBook book01("TESTTEST");

	CBook book02 = book01;	// 이게 되네?

	book01.name();

	book02.name();

	return 0;
}
*/


/*
// 동적으로 할당하는 경우 문제 발생!!  => [메모리 해결] 깊은 복사 (Deep Copy)로 해결!!

#include <iostream>
using namespace std;

class CBook
{
private:
	char* title;
	char* author;
	int price;
public:
	void move(int num) {};
	void name();	// 선언!!

	CBook();					// 생성자!!! (constructor)	-	기본 생성자.
	CBook(int reset);			// 생성자!!! (constructor)	-	데이터 생성차(초기화).
	CBook(const char* pStr);	// 생성자!!! (constructor)	-	동적 데이터 생성자.
	CBook(CBook& Cbc);			// 생성자!!! (constructor)	-	복사 생성자.
	~CBook();					// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price) { price = _price; }
	// 2. 클래스 사용 함수.
	void PricePrint() { cout << "가격은 " << price << "원 입니다." << endl; }
};

void CBook::name()	// 구현!!
{
	cout << title << endl;
	//cout << author << endl;
	//cout << price << author << endl;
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

CBook::CBook(const char* pStr)
{
	title = new char[strlen(pStr) + 1];		// 문장끝에 0, \n, null
	strcpy_s(title, strlen(pStr) + 1, pStr);

	cout << "생성자 호출3!!" << endl;
}

// 복사 생성자 정의
CBook::CBook(CBook& Cbc)
{
	title = new char[strlen(Cbc.title) + 1];		// 문장끝에 0, \n, null
	strcpy_s(title, strlen(Cbc.title) + 1, Cbc.title);

	cout << "생성자 호출4!!" << endl;
}

CBook::~CBook()
{
	delete[] title;
	cout << "소멸자 호출!!" << endl;
}

int main()
{
	// C++ 의 수식?
	int a = 10;
	int b(20);  // b = 20  // b생성자

	cout << "a:" << a << ", b:" << b << endl;

	//-----------------------------

	//CBook book01(10000);
	CBook book01("TESTTEST");

	//CBook book02 = book01;	// 이게 되네?
	CBook book02(book01);	// 위와 같다!!

	book01.name();

	book02.name();

	return 0;
}

// 결과 
a:10, b : 20
생성자 호출3!!
생성자 호출4!!
TESTTEST
TESTTEST
소멸자 호출!!
소멸자 호출!!

*/