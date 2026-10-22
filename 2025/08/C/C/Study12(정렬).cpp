
// 정렬..(sort)

// 스왑!!  두 변수의 값 바꾸기.
/*
#include <stdio.h>

int main()
{
	int a = 5;
	int b = 10;

	a = b;
	b = a;

	printf("a: %d\n", a);
	printf("b: %d\n", b);

	return 0;
}
*/
//--------------------------------
/*
#include <stdio.h>

int main()
{
	int a = 5;
	int b = 10;
	int temp = 0;

	// 교환전
	printf("a: %d\n", a);
	printf("b: %d\n", b);
	printf("\n");

	temp = a;
	a = b;
	b = temp;

	// 교환후
	printf("a: %d\n", a);
	printf("b: %d\n", b);
	printf("\n");

	return 0;
}
*/

/*
// 버블 정렬.. (다수의 수 정렬) - 무식한 정렬..
#include <stdio.h>

int main()
{
	int arr[] = { 9,17,5,6,124,
				  112,1,3,87,55 };

	//int arr[] = { 1,3,5,6,9,17,55,87,112,124 };   // 정렬!! => 검색을 빠르게 하기 위해서 필수!!!!

	int temp = 0;

	int length = sizeof(arr) / sizeof(arr[0]);

	int swapNum = 0;		// 교체 횟수

	int num = 0;			// 전체 횟수

	// 정렬전 데이터 확인.
	printf("\n 정렬 전 : ");
	for (int i = 0; i < length; i++)
	{
		printf("%d, ", arr[i]);
	}

	// 버블 정렬..
	for (int i = 0; i < length - 1; i++)
	{
		for (int j = 0; j < length - 1; j++)
		{
			if (arr[j] > arr[j + 1])   // 오름차순..
			{
				temp = arr[j + 1];
				arr[j + 1] = arr[j];
				arr[j] = temp;

				swapNum++;
			}

			num++;
		}
	}

	// 정렬후 데이터 확인.
	printf("\n 정렬 후 : ");
	for (int i = 0; i < length; i++)
	{
		printf("%d, ", arr[i]);
	}

	printf("\n\n 전체 횟수 : %d\n", num);
	printf(" 스왑 횟수 : %d\n", swapNum);

	return 0;
}
*/

/*
// 삽입 정렬..

#include <stdio.h>

int main()
{
	int arr[] = { 9,17,5,6,124,112,1,3,87,55 };
	//int arr[] = { 1,3,5,6,9,17,55,87,112,124 };   // 정렬!! => 검색을 빠르게 하기 위해서 필수!!!!

	int temp = 0;

	int length = sizeof(arr) / sizeof(arr[0]);

	int swapNum = 0;		// 교체 횟수

	int num = 0;			// 전체 횟수

	// 정렬전 데이터 확인.
	printf("\n 정렬 전 : ");
	for (int i = 0; i < length; i++)
	{
		printf("%d, ", arr[i]);
	}

	// 삽입 정렬...
	int j = 0;
	for (int i = 0; i < length; i++)
	{
		temp = arr[i];
		j = i - 1;

		while (j >= 0 && arr[j] > temp)
		{
			arr[j + 1] = arr[j];
			j--;

			swapNum++;  // 교환 횟수...

			num++;
		}

		arr[j + 1] = temp;

		if (!(j >= 0 && arr[j] > temp))
		{
			num++;
		}
	}

	// 정렬후 데이터 확인.
	printf("\n 정렬 후 : ");
	for (int i = 0; i < length; i++)
	{
		printf("%d, ", arr[i]);
	}

	printf("\n\n 전체 횟수 : %d\n", num);
	printf(" 스왑 횟수 : %d\n", swapNum);

	return 0;
}
*/