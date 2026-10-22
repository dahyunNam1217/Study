
/*
// 메모리 할당!! (C++)

// 메모리 동적 할당 (dynamic allocation) + 객체

//--------------------------------------------
// new 연산자!!

타입* 포인터이름 = new 타입;

// delete 연산자!!
delete 포인터이름;
*/

/*
#include <iostream>
using namespace std;

int main()
{
	int* ptr_int = new int;
	*ptr_int = 100;

	double* ptr_double = nullptr;

	cout << "ptr_int 메모리 주소: " << ptr_int << endl;
	cout << "ptr_int 값        : " << *ptr_int << endl;


	//cout << "ptr_double 메모리 주소: " << ptr_double << endl;	// 
	//cout << "ptr_double 값        : " << *ptr_double << endl;	// 초기화 또는 할당 전에는 사용하면 안됨!!!

	ptr_double = new double;

	*ptr_double = 100.123;

	cout << "ptr_double 메모리 주소: " << ptr_double << endl;
	cout << "ptr_double 값        : " << *ptr_double << endl;

	delete ptr_int;

	return 0;
}
*/