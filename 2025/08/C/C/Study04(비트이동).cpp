/*
// 비트 이동 연산자.  <<, >>

#include <stdio.h>

int main()
{
	unsigned char a = 4;		// 0000 0100
	unsigned char b = 8;		// 0000 1000

	printf("a: %d \n\n", a);
	printf("b: %d \n\n", b);

	a = 4 << 1;		// 0000 1000
	b = 8 << 2;		// 0010 0000

	printf("a: %d \n\n", a);
	printf("b: %d \n\n", b);

	unsigned char a2 = 1 << 8;		// 0000 0001  => 0000 0000  ?? 자릿수 확인.  오버플로우!!
	unsigned int  b2 = 1 << 8;		// 0000 0000 0000 0000 0000 0000 0000 0001
									// => 0000 0000 0000 0000 0000 0001 0000 0000

	printf("a2: %d \n\n", a2);
	printf("b2: %d \n\n", b2);

	a = 4 >> 1;		// 0000 1000
	b = 8 >> 2;		// 0010 0000

	printf("a: %d \n\n", a);  // 2
	printf("b: %d \n\n", b);  // 2

	return 0;
}
*/