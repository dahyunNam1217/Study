/*
// 배열.. (Array)

#include <stdio.h>

int main()
{
	int a00 = 1;
	int a01 = 33;
	int a02 = 47;
	int a03 = 100;
	int a04 = 155;

	printf(" %d\n", a00);
	printf(" %d\n", a01);
	printf(" %d\n", a02);
	printf(" %d\n", a03);
	printf(" %d\n", a04);

	//---------------------

	// 배열 초기화

	// 자료형    배열 이름  [ 크기 or 갯수  ]   =  { 값1, 값2 ... };
	    int    OneRoomAPT  [     5        ]   =  {  100,  255, 600, 522,  0 } ;


	int a[5] = { 1,33,47,100,155 };    // 선언과 동시에 초기화.

	int array[5] = {};					//	모두 0으로 초기화.

	int array2[5];						// 초기화 안함.(쓰레기값이 있음!!!) ==> 유의..선언후 초기화를 바로하면 괞찮음. 
	                                    // 초기화 안하고 바로 사용하면 문제발생!!

	int array3[5] = { 5,10 };			//	인덱스 0 = 5, 1 = 10, 나머지는 0으로 초기화함.

	int array4[] = { 11,22,33,44 };		//	배열의 크기가 원소의 크기로 자동으로 초기화.

	printf(" %d\n", a[0]);
	printf(" %d\n", a[1]);
	printf(" %d\n", a[2]);
	printf(" %d\n", a[3]);
	printf(" %d\n", a[4]);

	// 배열과 반복문의 좋은 궁합
	for (int i = 0; i < 5; i++)
	{
		printf(" %d\n", a[i]);

		printf(" array 배열의 인덱스 %d 의 값 : %d\n", i,  a[i]);
	}

	return 0;
}

*/

// 예제

// 배열안의 요소들의 총합을 구하는 코드를 작성해 보자.

// 조건!!

// 1. 배열(arr)과 배열의 총합을 가질 변수(sum)을 선언하다.
// 2. 반복문과 입력(scanf)을 이용해서 사용자에게 배열의 값들을 총 5개 입력 받는다.
// 3. 입력받은 값들을 sum 변수에 더한다.
// 4. sum 변수를 출력한다.

/*
#include <stdio.h>

int main()
{
	// 배열 선언
	int arr[5] = {};  // {1,2,3,4,5} 
	int sum = 0;

	// 자료 입력 (5번 반복)
	for (int i = 0; i < 5; i++)
	{
		printf("%d번째 값을 입력해주세요 : ", i + 1);

		scanf("%d", &arr[i]);

		printf("입력된 값은 : %d\n", arr[i]);
	}

	// 계산 (5번 반복)
	for (int i = 0; i < 5; i++)
	{
		// 배열을 합산
		//sum = sum + arr[i];
		sum += arr[i];
	}

	// 출력 (한번)
	printf("\n전체 합은 : %d\n", sum);

	return 0;
}
*/

/*
//---------------------------------------------------------

// 배열의 주소!! ==> 순차적이다...!! ?? 

// 배열의 크기 구하기.

#include <stdio.h>

int main()
{
	int array[3];    // arr[0] -> 1000,  arr[1] -> 1004, arr[2] -> 1008 byte

	//int arr[] = { 1,2,3,4,5 };
	//int arr2[] = { 151,2425,3456,444,589 };

	//printf("%d \n", sizeof(arr));		// 배열이 메모리 상에서 차지하고 있는 용량!!
	//									// int형은 4바이트, 4 * 5 = 20 의 용량.
	//printf("%d \n", sizeof(arr2));

	// 배열의 길이.
	int arr[] = { 1,2,3,4,5,6,7 };	
	int length = sizeof(arr) / sizeof(int);
	printf("arr배열의 길이는 : %d \n", length);

	int arr2[] = { 151,2425,3456,444,589,4,1,74,5,7,5,7,5,7,5 };	
	length = sizeof(arr2) / sizeof(int);
	printf("arr2배열의 길이는 : %d \n", length);

	return 0;
}
*/
/*
//---------------------------------------------------------

// 하드 코딩??? 딱딱한 코딩!! 프로그램소스내에 변경 불가능한 코드가 존재하면.

#include <stdio.h>

int main()
{
	int arr[5] = { 151,2425,3456,444,589 };

	for (int i = 0; i < 5; i++)
	{
		printf("arr 배열의 원소값은 %d \n", arr[i]);
	}

	//-------------------------------------

	int arr2[7] = { 151,2425,3456,444,589,9999,8888 };

	for (int i = 0; i < 7; i++)
	{
		printf("arr2 배열의 원소값은 %d \n", arr[i]);
	}
	return 0;
}
*/
/*
// (부분) 소프트 코딩.

#include <stdio.h>

int main()
{
	// 데이터 입력.
	int arr[] = { 151,2425,3456,4,45,5,4,6,4 };

	// 연산 & 출력
	int length = sizeof(arr) / sizeof(int);
	for (int i = 0; i < length; i++)
	//for (int i = 0; i < (sizeof(arr) / sizeof(int)); i++)
	{
		printf("arr2 배열의 원소값은 %d \n", arr[i]);
	}
	return 0;
}
*/