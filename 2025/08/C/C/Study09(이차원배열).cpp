/*
// 이차원 배열

#include <stdio.h>

int main()
{
	int arr[5] = { 1, 33, 47, 100, 150 };	//	선언과 동시에 초기화!!

	int tArr[2][3];		//	y, x

	//00,01,02
	//10,11,12

	// 11, 12, 13
	// 21, 22, 23  -> 이거 아님!!

	int tArr2[3][3] = { {1,2,3}, {4,5,6}, {7,8,9} };

	int tArr3[2][3] = 
	{
		{1,2,3},
		{4,5,6}
	};

	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			printf("%d, ", tArr3[i][j]);
		}
		printf("\n");
	}

	return 0;
}
*/


/*
// 이차원 배열의 입력과 출력 (숫자)
#include <stdio.h>

int main()
{
	int tArr[2][3] = {};

	// 입력 (이중for문)
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			printf("tArr[%d][%d] 입력 : ", i, j);
			scanf_s("%d", &tArr[i][j]);
		}		
	}

	printf("\n\n");

	// 출력 (이중for문)
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			printf("tArr[%d][%d] = %d : \n", i, j, tArr[i][j]);
		}
		printf("\n\n");
	}

	return 0;
}
*/