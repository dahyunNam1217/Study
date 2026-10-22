/*
#include <stdio.h>

int main()
{
	printf("헬로 월드\n");

	return 0;
}
*/

/*
#include <stdio.h>

int main()
{
	// 계산기 & 자판기

	// 정수
	int a;
	int b;

	a = 50;
	b = 100;

	printf("A 의 값은 %d 입니다\n", a);
	printf("B 의 값은 %d 입니다\n", b);	

	int c;
	c = a + b;

	printf("C 의 값은 %d 입니다\n", c);

	printf("A 의 값은 %d , B 의 값은 %d 입니다\n", a , b);

	// 실수 (형식 지정자!!  %f)
	float fA = 1.3f;
	double dB = 1.642332f;

	printf("fA 의 값은 %f 입니다\n", fA);
	printf("dB 의 값은 %f 입니다\n", dB);

	printf("fA 의 값은 %f , dB 의 값은 %f 입니다\n", fA, dB);

	printf("fA + dB 의 값은 %f 입니다\n", fA + dB);

	return 0;
}
*/


/*
// 키보드 입력 받기.

#include <stdio.h>

#define _CRT_SECURE_NO_WARNINGS

int main()
{
	int input;

	printf("\n\n 입력받는 값 : ");
	scanf("%d", &input);   // 키보드 입력을 대기함...     // 32 bit
	//scanf_s("%d", &input);   // 키보드 입력을 대기함...   // 64 bit

	printf("\n입력된 데이터는 %d 입니다.\n", input);

	// 여러개 처리.
	int input2;
	printf("\n\n 입력받는 값 2개: ");
	scanf("%d %d", &input, &input2);

	printf("\n입력된 데이터는 %d , %d 입니다.\n", input, input2);

	return 0;
}
*/

/*
// 상수   const

#include <stdio.h>

int main()
{	
	//double PI = 3.1415;

	// 상수화
	const double PI = 3.1415;

	// PI = 4.0f;   상수화 시에는 변경 불가능.!!

	printf("PI = %f", PI);

	return 0;
}
*/

/*
// 초기화의 중요성!!  메모리 초기화!! 매우매우매우매우매우매우매우매우매우매우 중요!!!
#include <stdio.h>

int main()
{
	int a = 0;

	a = 50;

	printf("%d", a);
	return 0;
}
*/