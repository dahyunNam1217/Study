/*
// 예외 처리 (Exception Handling)

// 프로그램 실행중에 일어나는 비정상적인 상황.

// 예 > 나눗셈 프로그램에서 입력값을 받는데 0이 들어오는 상황.

#include <iostream>
using namespace std;

int main()
{
	int a, b;
	
	cout << "두개의 정수를 입력하세요 : ";
	cin >> a >> b;
	cout << a << "를 " << b << "로 나눈몫은 " << a / b << " 입니다." << endl;

	return 0;
}

// 10, 2  --> 정상!

// 5, 0   --> 비정상!!

#include <iostream>
using namespace std;

int main()
{
	int a, b;

	cout << "두개의 정수를 입력하세요 : ";
	cin >> a >> b;

	if (b < 0)
	{
		cout << "B의값이 0보다 작습니다.";
		return 0;
	}
	else if(1) {}
	else if(0) {}

	cout << a << "를 " << b << "로 나눈몫은 " << a / b << " 입니다." << endl;

	return 0;
}


#include <iostream>
using namespace std;

int main()
{
	int a, b;

	cout << "두개의 정수를 입력하세요 : ";
	cin >> a >> b;

	if (b == 0)   // 1. 나누는 수가 0이라면 (예외처리)
	{
		cout << "나누는 수가 0이 될수 없읍니다." << endl;
	}
	else
	{
		cout << a << "를 " << b << "로 나눈몫은 " << a / b << " 입니다." << endl;
	}

	return 0;
}
*/

/*
//------------------------------------
// C++에서 제공하는 예외처리 메카니즘.  
// try ~ catch (시도하다, 잡다),  throw(던지다)

#include <iostream>
using namespace std;

int main()
{
	int a, b;

	cout << "두개의 정수를 입력하세요 : ";
	cin >> a >> b;

	try {

		if (b == 0) throw b;

		cout << a << "를 " << b << "로 나눈몫은 " << a / b << " 입니다." << endl;
	}

	catch (int exception)
	{
		cout << "예외발생!!, 나누는 수가 " <<  b  << "이(가) 될수 없읍니다." << endl;
	}

	return 0;
}
*/

/*
// 함수 예외 처리 (Function Exception Handling)

#include <iostream>
using namespace std;

void func(int a, int b)
{
	if (b == 0) throw b;  // 참고로 기본데이터형(int,char..) 뿐만 아니라 객체(Object)도 예외로 던질 수 있습니다.
	cout << a << "를 " << b << "로 나눈몫은 " << a / b << " 입니다." << endl;
}

int main()
{
	int a, b;

	cout << "두개의 정수를 입력하세요 : ";
	cin >> a >> b;

	try {
		func(a, b);
	}

	catch (int exception)
	{
		cout << "예외발생!!, 나누는 수가 " << b << "이(가) 될수 없읍니다." << endl;
	}

	return 0;
}
*/

/*
// 스택 풀기  (예외 처리 던지는 과정)  (Stack Unwinding)

#include <iostream>
using namespace std;

void func1() { throw 0; }
void func2() { func1(); }
void func3() { func2(); }
void func4() { func3(); }

//  func4() --> func3() --> func2() --> func1()

int main()
{
	try {
		func4();
	}

	catch (int exception) {
		cout << "예외발생, " << exception << "!" << endl;
	}

	return 0;
}
*/