
// 참조자..  (Reference)
/*
#include <iostream>
using namespace std;

//int main()
//{
//	int a = 50;
//	int& aa = a;    // AKA.. 별명!!
//
//	return 0;
//}

int main()
{
	int num1 = 50;
	int& num2 = num1;	//  num1을 참조하는 num2
						//	num1과 같은 메모리 공간의 주소를 사용.

	// 내용
	cout << "num1 : " << num1 << endl;
	cout << "num2 : " << num2 << endl;

	// 주소는?
	cout << "&num1 : " << &num1 << endl;
	cout << "&num2 : " << &num2 << endl;

	return 0;
}
*/

//----------------------------------
/*
#include <iostream>
using namespace std;

int main()
{
	int num1 = 50;
	int& num2 = num1;
	int& num3 = num1;
	int& num4 = num3;
	
	// 주소는?
	cout << "&num1 : " << &num1 << endl;
	cout << "&num2 : " << &num2 << endl;
	cout << "&num3 : " << &num3 << endl;
	cout << "&num4 : " << &num4 << endl;

	return 0;
}
*/
//----------------------------------
/*
// 참조를 이용한 Call by Reference
#include <iostream>
using namespace std;

void Swap(int ref1, int ref2)  // call by value.
{
	int temp = ref1;
	ref1 = ref2;
	ref2 = temp;
}

int main()
{
	int num1 = 5;
	int num2 = 10;

	cout << num1 << endl;
	cout << num2 << endl;

	Swap(num1, num2);

	cout << num1 << endl;
	cout << num2 << endl;

	return 0;
}
*/
//----------------------------------------------------
/*
#include <iostream>
using namespace std;

void Swap(int& ref1, int& ref2)  // call by reference ?!!!
{
	int temp = ref1;
	ref1 = ref2;
	ref2 = temp;
}

int main()
{
	int num1 = 5;
	int num2 = 10;

	cout << num1 << endl;
	cout << num2 << endl;

	Swap(num1, num2);

	cout << num1 << endl;
	cout << num2 << endl;

	return 0;
}
*/