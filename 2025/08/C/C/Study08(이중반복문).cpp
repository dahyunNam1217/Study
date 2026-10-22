/*
// 이중 반복문..

#include <stdio.h>

int main()
{
	//for (int i = 0; i < 3; i++)
	//{
	//	printf("-- 바깥 for문 시작 -- i : %d\n", i);

	//	for (int j = 0; j < 3; j++)
	//	{
	//		printf("   안쪽 for문 시작 -- j : %d\n", j);

	//	}

	//	printf("-- 바깥 for문 끝 -- \n");
	//}

	for (int y = 0; y < 3; y++)
	{
		printf("-- 바깥 for문 시작 -- y : %d\n", y);

		for (int x = 0; x < 3; x++)
		{
			printf("   안쪽 for문 시작 -- x : %d , y : %d\n", x, y);
		}

		printf("-- 바깥 for문 끝 -- \n");
	}

	return 0;
}
*/
/*
// 문제!!

// 이중반복문을 이용하여
// 0 부터 5까지의 숫자를 출력하는 코드를 3번 반복하자..
#include <stdio.h>

int main()
{
	//printf("012345\n");
	//printf("012345\n");
	//printf("012345\n");

	for (int y = 0; y < 3; y++)
	{
		for (int x = 0; x <= 5; x++)
		{
			printf("%d", x);
		}
		printf("\n");
	}

	return 0;
}
*/

/*
// 실습!!!

// 직각 삼각형 만들기..
// 입력받은 n 만큼 높이를 가지고 있는 직각 삼각형을 만들어 보자.

#include <stdio.h>

int main()
{
	int num = 0;

	// 입력
	scanf_s("%d", &num);

	for (int y = 0; y < num ; y++)		//	Y 축
	{
		//for (int x = 0; x < y + 1; x++)	//	X 축
		for (int x = 0; x <= y ; x++)	//	X 축
		{
			// 별출력
			printf("*");
		}
		// 줄바꿈
		printf("\n");
	}

	return 0;
}
*/
/*
// 복습!!!

// 직각 역삼각형 만들기..
// 입력받은 n 만큼 높이를 가지고 있는 직각 역 삼각형을 만들어 보자.

#include <stdio.h>

int main()
{
	int num = 0;

	// 입력
	scanf_s("%d", &num);

	for (int y = 0; y < num; y++)			//	Y 축
	{
		//for (int x = 0; x < y + 1  ; x++)	//	X 축 증가..  -> 순방향
		for (int x = 0; x < num - y ; x++) //	X 축 증가..  -> 역방향
		{
			// 별출력
			printf("*");
		}
		// 줄바꿈
		printf("\n");
	}

	return 0;
}
*/

/*
//============================================================
// 다양한 증감 조건...

#include <stdio.h>

int main()
{
	int num = 0;

	// 입력
	scanf_s("%d", &num);

	for (int y = 0; y < num; y++)			//	Y 축
	{
		for (int x = 0; x < (y * 2 + 1) ; x++)	//	X 축 증가..  -> 순방향		
		{
			// 별출력
			printf("*");
		}
		// 줄바꿈
		printf("\n");
	}

	return 0;
}
*/

// 실습!!!

// 피라미드 출력하기!!!???

// 공백 " ", 별 *, 이중포문.
// 이용해서 피라미드 모양을 만즐어 봅시다.
//  피라미드 높이 입력 받음..

/*
 
// 정답 1번. 

#include <stdio.h>

int main()
{
	int num = 0;

	// 입력
	scanf_s("%d", &num);

	// #1.for문 
	for (int y = 0; y < num; y++)			//	Y 축
	{
		// #2.for문 공백 출력
		for (int x = 0; x < num - y; x++)
		{
			// 공백 출력.(임시#)
			printf(" ");
		}

		//// 별출력 (test)
		//printf("*");

		// #3.for문 별 출력
		for (int x = 0; x <= y; x++)	//	X 축
		{
			// 별 출력.
			printf("*");
		}

		// #4.for문 별 출력
		for (int x = 0; x <= y - 1; x++)	//	X 축
		{
			// 별 출력.
			printf("*");
		}

		// 줄바꿈
		printf("\n");

	}

	return 0;
}
*/
//--------------------------------------------
/*
// 정답 2번.

#include <stdio.h>

int main()
{
	int num = 0;

	// 입력
	scanf_s("%d", &num);

	// #1.for문 
	for (int y = 0; y < num; y++)			//	Y 축
	{
		// #2.for문 공백 출력
		for (int x = 0; x < num - y; x++)
		{
			// 공백 출력.(임시#)
			printf("%%");
		}

		// #3.for문 별 출력
		for (int x = 0; x <= y * 2; x++)	//	X 축
		{
			// 별 출력.
			printf("*");
		}

		// 줄바꿈
		printf("\n");
	}

	return 0;
}
*/