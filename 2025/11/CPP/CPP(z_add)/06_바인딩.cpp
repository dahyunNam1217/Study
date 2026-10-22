/*
// 바인딩

사전적 의미 : 프로그래밍에서 값들이 확정되어 변경할수 없는 구속(Bind)상태가 되는것.

웹 개발 : 데이터를 특정 위치에 동적으로 연결하는 것을 의미한다.
APP 개발 : 프로그램의 어떤 기본 단위가 가질수 있는 구성요소의 구체적인 값, 성격을 확정하는 것을 말한다.


정적 바인딩 : 컴파일시 이미 정해진 주소.
동적 바인딩 : 컴파일시 함수를 호출할때 결정.

실행이전에 값이 확정 되면 정적바인딩(static binding) = > int num = 10;  >> 일반 함수, 일반 변수 할당.
실행이후에 값이 확정 되면 동적바인딩(dynamic binding)					 >> 가상 함수, 변수 동적 할당.
*/

/*
///////////////////////////////////////////////
// 예시 > 정적 바인딩

#include <iostream>
using namespace std;

class Parents {
public:
	void func() {
		cout << "Parent func()" << endl;
	}
};

class Child : public Parents {
public:
	void func() {
		cout << "Child func()" << endl;
	}
};


int main()
{
	Parents p1;		//	정적 바인딩
	p1.func();

	Parents p2;		//	정적 바인딩
	p2.func();

	return 0;
}
*/

/*
///////////////////////////////////////////////
// 예시 > 동적 바인딩

// virtual 을 붙일경우 자식 클래스에 같은 함수가 있으면 자식 클래스 호출.

#include <iostream>
using namespace std;

class Parents {
public:
	virtual void func() {
		cout << "Parent func()" << endl;
	}
};

class Child : public Parents {
public:
	void func() {
		cout << "Child func()" << endl;
	}
};


int main()
{
	Parents* p1 = new Parents;		//	동적 바인딩
	p1->func();

	Parents* p2 = new Child;		//	동적 바인딩
	p2->func();

	delete p1;
	delete p2;

	return 0;
}
*/