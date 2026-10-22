/*
// 포인터..

// 동 주소(옛날) : 서울시 서대문구 창천동 20 - 41

// 도로명 주소 : 서울시 서대문구 신촌로 121 아남인베스텔 2층 201호


// 메모리 어드레스 = 주소!!

서울시 서대문구 창천동 = 서울시 서대문구 신촌로 121 아남인베스텔 2층 201호

*서울시 서대문구 창천동  == 서울시 서대문구 신촌로 121 아남인베스텔 2층 201호

*/

/*
#include <stdio.h>

int main()
{
	// int *p = NULL;
	// int * p = NULL;
	// int* p = NULL;  // 형식은 같음.

	int* p = NULL;

	int num = 15;

	p = &num;

	printf("int 변수 num의 주소  : %d\n", &num);
	printf("포인터 p의 값        : %d\n", p);

	printf("num의 값             : %d\n", num);
	printf("포인터 p가 가리키는 값: %d\n", *p);

	// scanf!!!
	scanf_s("%d", &num);

	printf("num의 값             : %d\n", num);

	return 0;
}

// 참조 연산자. * (=곱셈연산자)

#include <stdio.h>

int main()
{
	int* p = NULL;
	int num = 15;

	p = &num;

	printf("int 변수 num의 주소  : %d\n", &num);
	printf("포인터 p의 값        : %d\n", p);
	printf("포인터 p가 가리키는 값: %d\n", *p);   // 참조!!!

	return 0;
}
*/

// 사용.
/*

#include <stdio.h>

int main()
{
	int* p = NULL; // NULL, 0 , nullptr
	int num = 15;

	p = &num;

	printf("포인터 p가 가리키는 값: %d\n", *p);   // 참조!!!
	printf("num의 값             : %d\n", num);
	printf("\n");

	*p += 5;
	printf("포인터 p가 가리키는 값: %d\n", *p);
	printf("num의 값             : %d\n", num);
	printf("\n");

	(*p)++;
	printf("포인터 p가 가리키는 값: %d\n", *p);
	printf("num의 값             : %d\n", num);
	printf("\n");

	*p++;  // 증감연산자(++,--) 가 참조연산자(*)보다 우선순위가 높다.
	printf("포인터 p가 가리키는 값: %d\n", *p);
	printf("num의 값             : %d\n", num);
	printf("\n");

	return 0;
}
*/

/*
// 함수와의 캐미!! (함수와의 궁합)

#include <stdio.h>

// 함수 선언
void numPlus(int num)
{
	num += 5;
	printf("함수내 num값 : %d \n", num);
}

int numPlus2(int num)
{
	num += 5;
	printf("함수내 num값 : %d \n", num);

	return num;
}

void numPlus3(int *num)
{
	*num += 5;
	printf("함수내 *num값 : %d \n", *num);
}


// 메인
int main()
{
	int num1 = 15;

	printf("\n num1 값 : %d \n", num1);

	//------------------------------
	numPlus(num1);

	printf("\n numPlus()함수 사용후  num1 값 : %d \n", num1);

	//------------------------------

	int num2 = numPlus2(num1);

	printf("\n numPlus2()함수 사용후  num2 값 : %d \n", num2);

	num1 = num2;

	printf("\n numPlus2()함수 사용후  num1 값 : %d \n", num1);

	//------------------------------

	numPlus3(&num1);
	printf("\n numPlus3()함수 사용후  num1 값 : %d \n", num1);

	return 0;
}
*/

/////////////////////////////////////////////////////
// Call by Value & Call By Reference

/*
// Call by Value
#include <stdio.h>

void swap(int a, int b)
{
	int temp = 0;

	temp = a;
	a = b;
	b = temp;

	printf("swap 내부 : a = %d, b = %d \n\n", a, b);
}

int main()
{
	int a = 10;
	int b = 20;

	printf("swap 전 : a = %d, b = %d \n\n", a, b);

	swap(a, b);

	printf("swap 후 : a = %d, b = %d \n\n", a, b);

	return 0;
}
*/

/*
// Call By Reference
#include <stdio.h>

void swap(int *a, int *b)
{
	int temp = 0;

	temp = *a;
	*a = *b;
	*b = temp;

	printf("swap 내부 : a = %d, b = %d \n\n", *a, *b);
}

int main()
{
	int a = 10;
	int b = 20;

	printf("swap 전 : a = %d, b = %d \n\n", a, b);

	swap(&a, &b);

	printf("swap 후 : a = %d, b = %d \n\n", a, b);

	return 0;
}
*/
/*
// 실습

// 포인터로 자리변경하는 프로그램.(키 비교)

// 1. 키가 작은 학생은 왼쪽에, 키가 큰 학생은 오른쪽에
// 2. 학생들의 키를 정수로 입력받는다.
// 3. 왼쪽 학생은 left, 오른쪽 학생은 right 에 입력 받고
// 4. 포인터 & 함수를 이용해서 값을 교환한다.

// 180
// 160
// 왼쪽: 160, 오른쪽 : 180

#include <stdio.h>

void SwapStudent(int* a, int* b)
{
	int temp = 0;

	if (*a > *b)
	{
		temp = *a;
		*a = *b;
		*b = temp;
	}
}

int main()
{
	// 변수
	int left = 0, right = 0;

	// 입력
	scanf_s("%d", &left);
	scanf_s("%d", &right);

	// 함수 호출
	SwapStudent(&left, &right);

	// 출력
	printf("왼쪽 : %d, 오른쪽 : %d \n", left, right);

	return 0;
}
*/

// 포인터 연산과 배열...

//  배열의 이름이 주소값!!! ==> ?

// 배열의 이름은 포인터 변수와 같은 기능을 한다.
// 첫번째 요소의 주소값을 나타낸다.
/*
#include <stdio.h>

int main()
{
	int arr[5] = { 10,20,30,40,50 };
	int* arrPtr = arr;

	printf("%d\n", *arrPtr);
	printf("%d\n", arr[0]);

	return 0;
}
*/

/*
// 포인터 연산 !!!

#include <stdio.h>

int main()
{
	int arr[5] = { 10,20,30,40,50 };
	double arr2[5] = { 10.1,20.2,30.3,40.4,50.5 };

	int* arrPtr = arr;
	double* arrPtr2 = arr2;

	printf("포인터 주소  : %d , %d\n", arrPtr++, arrPtr2++);
	printf("증가 연산후  : %d , %d\n", arrPtr, arrPtr2);
	printf("변수 값      : %d , %.2f\n", *arrPtr, *arrPtr2);

	arrPtr += 2;
	arrPtr2 += 2;

	printf("증가 연산후  : %d , %d\n", arrPtr, arrPtr2);
	printf("변수 값      : %d , %.2f\n", *arrPtr, *arrPtr2);

	// i x 자료형의 크기 = 배열 i
	// *(arr + i) == arr[i]

	return 0;
}
*/
/*
// 포인터를 이용한 버블 정렬. (Sort)

// 10개의 값을 이어받아 오름차순으로 정렬하는 함수를 만든다.
// 포인터를 이용해서 Main에 있는 원래 배열의 값을 바꾸어야 함.
// 바꾼 후 정렬된 배열을 출력한다.

// 입력 : 10 5 8 2 9 1 4 6 11 15

// 출력 : 1 2 4 5 6 8 9 10 11 15

#include <stdio.h>

void BubbleSort(int* arr);

int main()
{
	// 데이터 초기화.
	int arr[10] = {};

	// 입력
	printf("입력 : ");
	for (int i = 0; i < 10; i++)
	{
		scanf_s("%d", &arr[i]);
	}
	printf("\n");

	// 함수 호출
	BubbleSort(arr);

	// 출력
	printf("출력 : ");
	for (int i = 0; i < 10; i++)
	{
		printf("%d ", arr[i]);
	}

	return 0;
}

void BubbleSort(int* arr)
{
	int temp = 0;

	for (int i = 0; i < 10 - 1; i++)
	{
		for (int j = 0; j < 10 - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
}
*/

//--------------------------------
// 상수 포인터
/*
#include <stdio.h>

int main()
{
	//double PI = 3.1415;

	// 상수화 (변수)
	const double PI = 3.1415;

	// PI = 4.0f;   상수화 시에는 변경 불가능.!!

	printf("PI = %f", PI);

	return 0;
}
*/
/*
//--------------------------------

#include <stdio.h>

int main()
{
	int num = 10;
	int* ptr1 = &num;
	const int* ptr2 = &num;

	*ptr1 = 20;  // 가능!!
	num = 30;    // 가능!!

	*ptr2 = 40;	 // 불가능!!

	return 0;
}
*/
/*
//--------------------------------
// 포인터 상수화..

#include <stdio.h>

int main()
{
	int num1 = 10;
	int num2 = 20;

	int*       ptr1 = &num1;
	int* const ptr2 = &num1;


	ptr1 = &num2;   // 가능!!

	*ptr2 = 30;		// 가능!! ??

	ptr2 = &num2;   // 불가능!! 주소 변경이 안됨!!


	const int* const ptr2 = &num1;


	return 0;
}

//--------------------------------
// 포인터 주소 변경 & 값 변경 ==> 다 안되도록

#include <stdio.h>

int main()
{
	int num1 = 10;
	int num2 = 20;

	int* ptr1 = &num1;
	const int* const ptr2 = &num1;


	ptr1 = &num2;   // 가능!!

	*ptr2 = 30;		// 불가능!! 값 변경이 안됨!!

	ptr2 = &num2;   // 불가능!! 주소 변경이 안됨!!


	return 0;
}
*/
/*
// 이중 포인터 & 포인터 배열

#include <stdio.h>

int main()
{
	int num = 10;
	int* ptr;
	int** pptr;

	ptr = &num;
	pptr = &ptr;

	printf("num    : %d,  *ptr : %d, **ptr : %d\n", num, *ptr, **pptr);

	printf("num 주소: %d,  *ptr 값 : %d, **ptr 값 : %d\n", &num, ptr, *pptr);

	printf("ptr 주소: %d,  pptr 값 : %d\n", &ptr, pptr);

	return 0;
}
*/

// 포인터 배열
/*
#include <stdio.h>

int main()
{
	int num1 = 10;
	int num2 = 20;
	int num3 = 30;

	int* parr[3];

	parr[0] = &num1;
	parr[1] = &num2;
	parr[2] = &num3;

	for (int i = 0; i < 3; i++)
	{
		printf("parr[%d] : %d\n", i, *parr[i]);
	}

	return 0;
}
*/

/*
// 정리 내용..

#include <stdio.h>

int main()
{
	int arr[5] = { 1,3,5,7,9 };
	double arr2[5] = { 1.1,3.3,5.5,7.7,9.9 };

	int* arrPtr = arr;
	double* arrPtr2 = arr2;

	printf("%d %lf %d %d \n", *arrPtr, *arrPtr2, arrPtr, arrPtr2);

	(*arrPtr)++;    // 값을 1 더하기.
	*arrPtr2++;		// 다음 데이터를 불러오기

	printf("%d %lf %d %d \n", *arrPtr, *arrPtr2, arrPtr, arrPtr2);

	return 0;
}
*/