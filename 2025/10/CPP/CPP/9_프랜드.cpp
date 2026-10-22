/*
// 프랜드 (friend)

A 클래스, B 클래스 = 친구사이..

// 친구 선언

class A
{
	friend class B;

	// ...
};

// friend 선언이 위치하는 영역은 아무곳이라도 상관없음.
// private 영역내에 있거나  public 영역내에 있어도 아무런 상관이 없다.
*/

/*
#include <iostream>
using namespace std;

class B;		// 함수 선언처럼 클래스 가 있음을 미리 알림.

class A {
private:
	int aData;
public:
	A(int _data)
	{
		aData = _data;
	}
	void ShowData(B b);

	friend class B;     // 정말 특별한 경우에만 사용하도록 권장!!
};

class B {
private:
	//friend class A;
	int bData;
public:
	//friend class A;
	B(int _data)
	{
		bData = _data;
	}
	void ShowData(A a)
	{
		cout << " a.data:" << a.aData << endl;
	}

	friend class A;
};

void A::ShowData(B b)
{
	cout << " b.data:" << b.bData << endl;
}

int main()
{
	A a(10);
	B b(20);

	a.ShowData(b);
	b.ShowData(a);

	return 0;
}
*/