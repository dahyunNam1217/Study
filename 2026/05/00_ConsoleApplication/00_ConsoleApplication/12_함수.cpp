/*
// 함수  (fx)  

// (funtion)

[반환자료형] [함수명]  [매개 변수 목록 = 입력값]
{ // 함수 몸체

	반환 타입 (return type);
}
*/

/*
#include <stdio.h>

// 함수 정의 + 구현 !!
int bigNum(int num01, int num02)  // 입력값 둘 중에 큰 값을 리턴!!
{
	if (num01 >= num02)
	{
		return num01;
	}
	else
	{
		return num02;
	}
}

int main()
{
	int result = 0;

	result = bigNum(3, 5);
	printf("%d\n", result);

	printf("%d\n", bigNum(3, 1));

	result = bigNum(7, 5);
	printf("%d\n", result);

	return 0;
}

// 결과
5
3
7
*/

/*
#include <stdio.h>

// 함수 정의!!
int bigNum(int num01, int num02);

// 프로그램 메인
int main()
{
	int result = 0;

	result = bigNum(3, 5);
	printf("%d\n", result);

	printf("%d\n", bigNum(3, 1));

	result = bigNum(7, 5);
	printf("%d\n", result);

	return 0;
}

// 함수 구현!!
int bigNum(int num01, int num02)  // 입력값 둘 중에 큰 값을 리턴!!
{
	if (num01 >= num02)
	{
		return num01;
	}
	else
	{
		return num02;
	}
}
*/