/*
// 타입 변환(type conversion)

//1. 묵시적 타입 변환 (자동 타입 변환)
//2. 명시적 타입 변환 (강제 타입 변환)

///////////////////////////////////
// 묵시적 타입 변환

#include <stdio.h>

int main()
{
	char ch = 200;		// -128 ~ 127
	int num01 = 3.14;	//	정수형
	double num02 = 5;	//	실수형

	printf("%d\n", ch);
	printf("%d\n", num01);
	printf("%f\n", num02);

	return 0;
}

// 결과
 
-56
3
5.000000
*/

/*
#include <stdio.h>

int main()
{
	double num01 = 5 + 3.14;
	double num02 = 5.0f + 3.14;

	printf("%f\n", num01);
	printf("%f\n", num02);

	return 0;
}
// 결과
8.140000
8.140000
*/

/*
///////////////////////////////////
// 명시적 타입 변환

#include <stdio.h>

int main()
{
	int num01 = 1;
	int num02 = 4;

	double result01 = num01 / num02;
	double result02 = (float)num01 / num02;		// 얻고자하는값이 명확하면 명시적으로 처리.

	printf("%f\n", result01);
	printf("%f\n", result02);

	return 0;
}

// 결과
0.000000
0.250000
*/