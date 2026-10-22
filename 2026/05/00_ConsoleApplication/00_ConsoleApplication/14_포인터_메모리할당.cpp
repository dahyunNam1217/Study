
/*
// C  언어 : 포인터 -> 메모리 주소
// C++언어 : 클래스 -> 객체지향프로그래밍


// 포인터의 개념

포인터란 메모리의 주소값을 저장하는 변수!! 포인터 변수!!

char 형  = 문자 저장 'a'
int 형   = 정수 저장 10, 20,99
float 형 = 실수 저장 3.14  19.956413

포인터 형 = 주소값??

서울 서대문구 신촌로 121 아남인베스텔 2층 201호

(우) 03780(지번)창천동 20 - 41


구주소 (동 주소) : 서울 서대문구 창천동 20 - 41  -> 문자 주소
도로명 주소      : 서울 서대문구 신촌로 121	  -> 숫자 주소

*/

/*
#include <stdio.h>

int main()
{
	int num = 100;		// 변수 선언
	int* ptr = NULL;	// 포인터 선언

	////  다 가능..
	//int* p;		// 요즘 기준
	//int * p;
	//int *p;		// 예전 기준

	ptr = &num;

	//1. 주소 연산자 (&)
	//2. 참조 연산자 (*)

	printf(" int 의 변수 num의 주소 : %d \n", &num);
	printf(" 포인터 ptr 의 값       : %d \n", ptr);

	printf(" num의 값               : %d \n", num);
	printf(" 포인터 ptr가 가리키는 값: %d \n", *ptr);



	return 0;
}
*/

/*
//--------------------------
// 포인터 연산

// 포인터는 값을 증가 시키거나 감소하는등의 제한된 연산 만을 할수 있습니다.

#include <stdio.h>

int main()
{
	char* ptr_char = 0;
	int* ptr_int = NULL;
	double* ptr_double = 0x00;

	// 현재 가리키는 값
	printf("%#x \n", ptr_char);
	printf("%#x \n", ptr_int);
	printf("%#x \n", ptr_double);

	// 포인터 1증가
	printf("%#x \n", ++ptr_char);
	printf("%#x \n", ++ptr_int);
	printf("%#x \n", ++ptr_double);

	return 0;
}
// 결과
0
0
0
0x1
0x4
0x8
*/

/*
// 포인터끼리의 비교 연산/ 대입 연산

#include <stdio.h>

int main()
{
	int num01 = 10;
	int num02 = 20;

	int* ptr_num01 = &num01;
	int* ptr_num02 = &num02;

	if (ptr_num01 != ptr_num02)	// 포인터 끼리 비교 연산
	{
		printf(" ptr_num01 = %d \n", *ptr_num01);
		printf(" ptr_num02 = %d \n", *ptr_num02);
		printf(" ptr_num01 != ptr_num02!!\n\n");

		ptr_num02 = ptr_num01;	// 포인터 끼리 대입 연산.
	}

	printf(" ptr_num01 = %d \n", *ptr_num01);
	printf(" ptr_num02 = %d \n", *ptr_num02);

	if (ptr_num01 == ptr_num02)	// 포인터 끼리 비교 연산
	{
		printf(" ptr_num01 ,ptr_num02 같은 주소를 가리키고 있음!!\n\n");
	}

	return 0;
}

// 결과
ptr_num01 = 10
ptr_num02 = 20
ptr_num01 != ptr_num02!!

ptr_num01 = 10
ptr_num02 = 10
ptr_num01, ptr_num02 같은 주소를 가리키고 있음!!
*/

/*
// 인수 전달 방법

1. 값에 의한 전달.(call by value)
2. 참조에 의한 전달.(call by reference)
*/

/*
////////////////////////////////////
// 값에 의한 전달.(call by value)

#include <stdio.h>
//int local(int);
void local(int num);  // 인간이 보기 좋도록...

int main()
{
	int var = 10;
	printf("%d\n", var);

	local(var);  // call by value

	printf("%d\n", var);

	return 0;
}

void local(int num)
{
	num += 10;
	printf("%d\n", num);
}

// 결과
10
20
10
*/

/*
////////////////////////////////////
// 참조에 의한 전달.(call by reference)

#include <stdio.h>
//int local(int*);
void local(int* num);  // 인간이 보기 좋도록...

int main()
{
	int var = 10;
	printf("%d\n", var);

	local(&var);  // call by reference

	printf("%d\n", var);

	return 0;
}

void local(int* num)
{
	*num += 10;
	printf("%d\n", *num);
}

// 결과
10
20
20


// 다양한 포인터

1. 포인터의 포인터 (이중 포인터)
2. void 포인터(void pointer)
3. 함수 포인터(function pointer)
4. 널 포인터(null pointer)
*/

/*
////////////////////////////////////
// 포인터의 포인터 (이중 포인터)

#include <stdio.h>

int main()
{
	int num = 10;				//	변수 선언
	int* ptr_num = &num;		//	포인터 선언
	int** pptr_num = &ptr_num;	//	포인터의 포인터 선언

	printf("%d\n", num);
	printf("%d\n", *ptr_num);
	printf("%d\n", **pptr_num);

	return 0;
}
// 결과
10
10
10

////////////////////////////////////
// void 포인터

데이터 타입을 명시하지 않은 포인터 입니다.
변수,함수,포인터등 어떠한 값도 가리킬수 있음.
포인터 연산, 메모리 참조와 같은 작업은 못함.

=> 주소값을 저장하는것 외에는 아무것도 못한다.
*/

/*
#include <stdio.h>

int main()
{
	int num = 10;				//	변수 선언
	void* ptr_num = &num;		//	포인터 선언

	printf("num = %d\n", num);
	//printf("ptr_num = %d\n", *ptr_num);	// 안됨? 피연산자를 모름.
	printf("ptr_num = %d\n", *(int*)ptr_num);

	*(int*)ptr_num = 20;	// void 포인터를 이용한 메모리 접근 가능!! , 명시적 타입 변환 후 사용 가능.

	printf("ptr_num = %d\n", *(int*)ptr_num);  
	return 0;
}
// 결과
num = 10
ptr_num = 10
ptr_num = 20
*/

/*
////////////////////////////////////
// 함수 포인터

int func(int, int);
void func1(int, int);

void (*ptr_func)(int, int);
// 함수 포인터의 포인터 타입은 함수의 반환값과 매개변수에 의해 결정 된다.
*/

/*
#include <stdio.h>

double add(double, double);
double mul(double, double);
double calculator(double, double, double (*calc)(double, double));

int main()
{
	double (*calc)(double, double) = NULL;  // 함수 포인터 선언
	double result = 0;

	double num01 = 3, num02 = 5;

	char oper = '*';

	switch (oper)
	{
		case '+':
			calc = add;
			break;
		case '*':
			calc = mul;
			break;
		default:
			break;
	}

	result = calculator(num01, num02, calc);

	printf("%lf\n", result);

	return 0;
}

double add(double num01, double num02)
{
	return num01 + num02;
}

double mul(double num01, double num02)
{
	return num01 * num02;
}

double calculator(double num01, double num02, double(*calc)(double, double))
{
	return calc(num01, num02);
}

// 결과
15.000000


////////////////////////////////////
// 널 포인터(null pointer)

0 이나 NULL 을 대입하여 초기화한 포인터를 널 포인터(null pointer)라고 함.
포인터가 아무것도 가리키지 않는다는 뜻.

(COM, OBJ) CMob;
CMob->release();	// 메모리 반환.
CMob = NULL;		// 포인터 초기화.
CMob = nullptr;		// 포인터 초기화.
*/


/*
////////////////////////////////////////////////////////////
// 메모리의 정적 할당
#include <stdio.h>

int main()
{
	//int arr[10];	// 자리 남음 현상.  10자리 기록!!!

	//arr[0] = 1;
	//arr[1] = 2;

	//printf("%d, %d, %d", arr[0], arr[1], arr[2]);

	int arr[3];		// 자리 부족 현상.   3자리 기록!!!

	arr[0] = 1;
	arr[1] = 2;
	arr[2] = 3;
	arr[3] = 4;
	arr[4] = 5;

	printf("%d, %d, %d", arr[0], arr[1], arr[2]);

	return 0;
	// 기록된 자리를 자동으로 삭제함.
}


////////////////////////////////////////////////////////////
// 메모리의 동적 할당 (포인터 이용)   (dynamic allocation)

malloc();		// 메모리 할당 함수. 중간에 유연하게 생성..

free();			// 메모리 할당한 만큼 수동으로 삭제해야 함.

calloc();		// 할당하고자 하는 메모리의 크기를 두개의 인수로 나누어 전달 받음.
				// 메모리 블록을 2개 사용.

realloc();		// 이미 할당된 메모리의 크기를 바꾸어 재 할당함.
*/

/*
#include <stdio.h>
#include <stdlib.h>

int main()
{
	int arr_len = 0;
	int* ptr_arr;

	printf("배열의 수 : ");
	scanf_s("%d", &arr_len);

	// 메모리 동적 할당.
	ptr_arr = (int*)malloc(arr_len * sizeof(int));	

	if (ptr_arr == NULL)
	{
		printf("메모리 할당 실패!!\n");
		exit(1);
	}

	for (int i = 0; i < arr_len; i++)
	{
		ptr_arr[i] = i + 1;
		printf("%d, ", ptr_arr[i]);
	}

	// 메모리 반환.
	free(ptr_arr);

	return 0;	
}

//결과
배열의 수 : 20
1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
*/