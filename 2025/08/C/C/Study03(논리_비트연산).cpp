/*
// 논리 연산자...

#include <stdio.h>

int main()
{
	int num = 0;
	printf("숫자입력 : ");
	scanf_s("%d", &num);		//	5를 넣어보자..

	printf(" num가 3보다 크고, 10보다 작습니까?  : %d \n", 3 < num && num < 10);
	printf(" num가 3보다 크고, 10보다 큽니까?    : %d \n", 3 < num && num > 10);

	printf(" num가 3보다 크거나, 10보다 작습니까?  : %d \n", 3 < num || num < 10);
	printf(" num가 3보다 크거나, 10보다 큽니까?    : %d \n", 3 < num || num > 10);

	return 0;
}
*/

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
	printf(" a : %d\n", a *= 2);
	printf(" a : %d\n", a /= 2);
	printf(" a : %d\n", a %= 2);

	return 0;
}
*/


// 비트 연산.

/*
{
	int a1 = 0;
	int a2 = 0;
	int a3 = 0;
	int a4 = 0;
	int a5 = 0;
	int a6 = 0;
	int a7 = 0;
	int a8 = 0;

	a1 = 1;
	a2 = 1;
	a3 = 0;

	printf("%d",a1 );

	 x32배 효율....
	//---------------

	unsigned char a1 = 0;		// 0000 0100
}
*/

/*
#include <stdio.h>

int main()
{
	// 0000 0001;  // 1
	// 0000 0010;  // 2
	// 0000 0011;  // 3
	// 0000 0100;  // 4 
	// 0000 0101;  // 5 
	// 0000 0110;  // 6 
	// 0000 0111;  // 7 
	// 0000 1000;  // 8 

	unsigned char a = 4;		// 0000 0100
	unsigned char b = 8;		// 0000 1000

	unsigned char c = a & b;	// 0000 0000

	printf("4와 8의 AND 연산값 : %d\n", c);

	a = 6;		// 0000 0110
	b = 13;		// 0000 1101

	c = a & b;	// 0000 0100 = 4

	printf("6와 13의 AND 연산값 : %d\n", c);

	a = 6;		// 0000 0110
	b = 13;		// 0000 1101

	c = a | b;	// 0000 1111 = 15

	printf("6와 13의 OR 연산값 : %d\n", c);

	a = 6;		// 0000 0110
	b = 13;		// 0000 1101

	c = a ^ b;	// 0000 1011 = 11

	printf("6와 13의 XOR 연산값 : %d\n", c);

	a = 6;		// 0000 0110
	c = ~a;		// 1111 1001 = 249

	printf("6와 13의 (NOT) 연산값 : %d\n", c);

	return 0;
}
*/