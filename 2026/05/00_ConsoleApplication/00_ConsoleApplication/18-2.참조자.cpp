
/*
// 참조자 (reference)

// C++ 에서 사용되는 기능.

int 변수이름;				//	변수의 선언
int& 참조자이름 = 변수이름;	//	참조자 선언  ( 메뚜기 = 유재석 ) -> AKA!!!
*/

/*
#include <iostream>
using namespace std;

int main()
{
	int x = 10; //	변수의 선언
	int& y = x; //	참조자 선언

	cout << "x:" << x << ", y:" << y << endl;

	y++;

	cout << "x:" << x << ", y:" << y << endl;

	cout << "x주소:" << &x << ", y주소:" << &y << endl;

	return 0;
}
*/

/*
// 함수의 인자로서 전달!!

#include <iostream>
using namespace std;

void Swap01(int x, int y);
void Swap02(int* x, int* y);
void Swap03(int&, int&);

int main()
{
	int num1 = 3;
	int num2 = 7;

	cout << "num1:" << num1 << ", num2:" << num2 << endl;

	Swap01(num1, num2);

	cout << "num1:" << num1 << ", num2:" << num2 << endl;	

	cout << "----------------------------------------------------" << endl;

	cout << "num1:" << num1 << ", num2:" << num2 << endl;

	Swap02(&num1, &num2);

	cout << "num1:" << num1 << ", num2:" << num2 << endl;

	cout << "----------------------------------------------------" << endl;

	cout << "num1:" << num1 << ", num2:" << num2 << endl;

	Swap03(num1, num2);

	cout << "num1:" << num1 << ", num2:" << num2 << endl;

	return 0;
}

void Swap01(int x, int y)
{
	int temp;

	temp = x;
	x = y;
	y = temp;

	cout << "x:" << x << ", y:" << y << endl;
}

void Swap02(int* x, int* y)
{
	int temp;

	temp = *x;
	*x = *y;
	*y = temp;

	cout << "*x:" << *x << ", *y:" << *y << endl;
}


void Swap03(int& x, int& y)
{
	int temp;

	temp = x;
	x = y;
	y = temp;

	cout << "x:" << x << ", y:" << y << endl;
}
*/