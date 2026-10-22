/*
// 사칙연산 ( +,-,*,/)  + 나머지값?  ( % )

#include <stdio.h>

int main()
{
	// 1 + 2 = 3;

	int a = 10;
	int b = 3;

	int sum = 0;

	sum = a + b;

	printf(" a + b = %d\n", sum);

	printf(" a + b = %d\n", a + b);		// 덧셈
	printf(" a - b = %d\n", a - b);		// 뺄셈
	printf(" a x b = %d\n", a * b);		// 곱셈
	printf(" a / b = %d\n", a / b);		// 나눗셈

	printf(" a %% b = %d\n", a % b);		// 나머지값.!!

	a = 351654;
	b = 100;
	printf(" a %% b = %d\n", a % b);		// 100분율을 추려낼때.

	a = 351654;
	b = 50;
	printf(" a %% b = %d\n", a % b);		// 50분율을 추려낼때.

	return 0;
}
*/

/*
// 증감 연산자.

#include <stdio.h>

int main()
{
	int a = 10;

	//a = a + 1;
	//printf(" a : %d\n", a);  // 확인

	//a = a - 1;
	//printf(" a : %d\n", a);  // 확인

	//a++;
	//printf(" a : %d\n", a);  // 확인

	//a--;
	//printf(" a : %d\n", a);  // 확인

	printf(" a : %d\n", a = a + 1);  // 확인		
	printf(" a : %d\n", a = a - 1);  // 확인

	printf(" a : %d\n", a++);  // 확인
	printf(" a : %d\n", a--);  // 확인

	// 전위 연산자..// 후위 연산자..
	a = 3;
	printf(" a : %d\n", ++a);
	printf(" a : %d\n", a++);
	printf(" a : %d\n", a);

	return 0;
}
*/

//---------------------------------------------------
/*

// 복합 대입 연산자..

#include <stdio.h>

int main()
{
	int a = 10;

	a = a + 2;
	printf(" a : %d\n", a);  // 확인

	a = a - 2;
	printf(" a : %d\n", a);  // 확인

	a += 2;
	printf(" a : %d\n", a);  // 확인

	a -= 2;
	printf(" a : %d\n", a);  // 확인

	// 코드 간략화..
	printf(" a : %d\n", a += 2);
	printf(" a : %d\n", a -= 2);

	return 0;
}
*/

/*
// 비교 연산자

#include <stdio.h>

int main()
{
	int input = 0;
	printf("숫자입력 : ");
	scanf_s("%d", &input);		//	5를 넣어보자..

	printf("input 값은 5와 같습니까?  %d \n", input == 5);    // 1이나 0으로 응답!!
	printf("input 값은 4와 같습니까?  %d \n", input == 4);

	printf("input 값은 5와 다릅니까?  %d \n", input != 5);    // 1이나 0으로 응답!!
	printf("input 값은 4와 다릅니까?  %d \n", input != 4);

	printf("input 값은 5보다 큽니까?  %d \n", input > 5);    // 1이나 0으로 응답!!
	printf("input 값은 4보다 큽니까?  %d \n", input > 4);

	printf("input 값은 5보다 크거나 같습니까?  %d \n", input >= 5);    // 1이나 0으로 응답!!
	printf("input 값은 4보다 크거나 같습니까?  %d \n", input >= 4);

	return 0;
}
*/