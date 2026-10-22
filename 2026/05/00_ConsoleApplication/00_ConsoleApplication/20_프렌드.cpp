/*
// 프렌드 (Friend)

A 클래스, B 클래스, 친구 사이!!

C++ 객체의 private 멤버에는 해당 객체의 public 멤버 함수만을 통해서 접근이 가능하다!!

경우에 따라 해당객체의 멤버함수가 아닌 경우에도 private 멤버에 접근 해야만 할 경우가 생김!!

매번 public 멤버 함수를 매번 만드는것은 비효율적!!


예외 처리!!

friend 키워드!! 함수의 원형에서만 사용해야함!!

영역 어디서든 위치할수 있다.


class A
{
	friend class B;	// 이렇게 되면 끝!!
	//...
};
*/

/*
#include <iostream>
using namespace std;

class B;

class A {
private:
	int aData;
public:
	A(int _data) { aData = _data; }
	void PrintData(B b);

	friend class B;
};

class B {
private:
	int bData;
public:
	B(int _data) { bData = _data; }
	void PrintData(A a);

	friend class A;
};


int main()
{
	A a(10);
	B b(20);

	a.PrintData(b);
	b.PrintData(a);

	return 0;
}

void A::PrintData(B b)
{
	cout << "aData : " << aData << endl;
	cout << "b.bData : " << b.bData << endl;
}

void B::PrintData(A a)
{
	cout << "bData : " << bData << endl;
	cout << "a.aData : " << a.aData << endl;
}
*/