/*
//------------------------------------- 
// C++ round 반올림 함수 원형과 설명.

round 함수

헤더 파일 : <cmath>

double round(double num);
float round(float num);
long double round(long double num);
double round(T x);

round 함수는 반올림을 하는 함수 입니다.
인자로 들어온 값을 반올림해서 반환하는 함수.

간단한 round 함수 예
round(3.2) -> 3이 반환
round(3.7) -> 4가 반환

round(-3.2) -> -3이 반환
round(-3.7) -> -4가 반환
*/

/*
/////////////////////////////////////////
// 예제
#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	double a1 = 3.2;
	double a2 = 3.7;
	double a3 = -3.2;
	double a4 = -3.7;

	cout << round(a1) << endl;
	cout << round(a2) << endl;
	cout << round(a3) << endl;
	cout << round(a4) << endl;

	return 0;
}
*/

/*
//-------------------------------------
// C++ trunc 버림 함수 원형과 설명.

trunc 함수

헤더 파일 : <cmath>

double trunc(double num);
float trunc(float num);
long double trunc(long double num);
double trunc(T x);

trunc 함수는 소수점 아래수는 0으로 만들어 버리는 함수 입니다.

간단한 trunc 함수 예
trunc(3.2) -> 3이 반환
trunc(3.7) -> 3이 반환

trunc(-3.2) -> - 3이 반환
trunc(-3.7) -> - 3이 반환
*/

/*
/////////////////////////////////////////
// 예제
#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	double a1 = 3.2;
	double a2 = 3.7;
	double a3 = -3.2;
	double a4 = -3.7;

	cout << trunc(a1) << endl;
	cout << trunc(a2) << endl;
	cout << trunc(a3) << endl;
	cout << trunc(a4) << endl;

	return 0;
}
*/

/*
//------------------------------------------------------------------
// C++ trunc, ceil, floor, round (버림, 올림, 내림, 반올림) 함수 비교.

#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	double a1 = 3.2;
	double a2 = 3.7;
	double a3 = -3.2;
	double a4 = -3.7;

	cout << "origin\t" << "trunc\t" <<  "ceil\t"  << "floor\t"  << "round" << endl;
	cout << a1 << "\t" << trunc(a1) << "\t" <<  ceil(a1) << "\t" <<  floor(a1) << "\t" <<  round(a1) << endl;
	cout << a2 << "\t" << trunc(a2) << "\t" <<  ceil(a2) << "\t" <<  floor(a2) << "\t" <<  round(a2) << endl;
	cout << a3 << "\t" << trunc(a3) << "\t" <<  ceil(a3) << "\t" <<  floor(a3) << "\t" <<  round(a3) << endl;
	cout << a4 << "\t" << trunc(a4) << "\t" <<  ceil(a4) << "\t" <<  floor(a4) << "\t" <<  round(a4) << endl;

	return 0;
}
*/