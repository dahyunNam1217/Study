/*
// 함수 오버로딩 (Function Overloading) : 함수명은 같으며 인자의 자료형이나 수가 다른 함수의 선언.
// C 에서는 허용하지 않음. C++ 에서는 가능. 두 함수의 이름이 같아도 컴파일러 에러가 일어나지 않음.

// 함수 오버로딩의 조건
// 1. 함수명이 같아야 한다.
// 2. 매개변수가 다르거나, 아니면 매개변수의 수가 같고 자료형이 달라야 한다.
// 3. 위의 조건이 만족하면 반환형의 차이는 상관없다.

#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }				//	add(3,4);
int add(double a, double b) { return a + b; }		//	add(3.1f, 4.1f);
float add(float a, float b) { return a + b; }		//	add(3.1f, 4.1f);
int add(int a, int b, int c) { return a + b + c; }	//	add(3,4,5);

void func(int a)
{
	cout << "void func(int a)가 호출됨!" << endl;
}

void func(int a, int b)
{
	cout << "void func(int a, int b)가 호출됨!" << endl;
}

int main()
{
	add(1.0, 2.0);	// 인텔리센스 자동기능!!
	add(1, 2);

	func(4);
	
	func(5, 6);

	return 0;
}
*/