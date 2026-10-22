
// typedef

//// 형식
//typedef (이름을 새로 부여하고자 하는 타입) (새로 준 타입의 이름)
//ex> struct HUMAN --> HUMAN

#include <stdio.h>

int add(int a, int b)
{
	return a + b;
}

typedef int CAL_TYPE;
typedef int Arrays[10];

typedef int (*Padd)(int, int);

int main()
{
	CAL_TYPE a = 10;
	printf("a = %d \n", a);

	Arrays arr = { 1,2,3,4,5,6,7,8,9,0 };
	printf("arr[3] : %d\n", arr[3]);

	Padd ptr = add;
	printf("add(3,5): %d", ptr(3, 5));

	return 0;
}