/*
// 반복문

#include <stdio.h>

int main()
{

	int a = 0;

	//printf("반복 %d\n", ++a);
	//printf("반복 %d\n", ++a);
	//printf("반복 %d\n", ++a);
	//printf("반복 %d\n", ++a);
	//printf("반복 %d\n", ++a);

	// for (초기식; 조건식; 증감식)
	// {
	// 	 반복될 내용.
	// }

	//for (int i = 0; i <= 10000 ; i++ )
	//{
	//	printf("반복 %d\n", i);
	//}

	//for ( ; a <= 10 ; )
	//{
	//	printf("반복 %d\n", a);
	//	++a;
	//}

	// 들여쓰기..
	//for (int i = 0; i <= 10; i++)	
	//	printf("반복 %d\n", i);
	//printf("단일 %d\n", a);
	
	for 
		(
			
			int 
			i
			= 
	0
			; i 
					<=
		10;
			i++)
		printf(
			"반복 %d\n"
			, i);	printf
			("단일 %d\n",
				a);

	
	return 0;
}

*/
//-----------------------------------
// 구구단

// 1번째!!
// for문을 이용해서 구구단 2단을 출력하자..

//  2 X 1 = 2
//  2 X 2 = 4
//  2 X 3 = 6
//  2 X 4 = 8
//  2 X 5 = 10
//  2 X 6 = 12
//  2 X 7 = 14
//  2 X 8 = 16
//  2 X 9 = 18
//  
//  // 2번째
//  // for문을 이용해서 입력을 받아 해당 구구단을 출력하자..
//  
//  출력할 구구단은 ? : 9
//  9 X 1 = 9
//  9 X 2 = 18
//  9 X 3 = 27
//  9 X 4 = 36
//  9 X 5 = 45
//  9 X 6 = 54
//  9 X 7 = 63
//  9 X 8 = 72
//  9 X 9 = 81

//-------------------------------------------------------------
/*
#include <stdio.h>

int main()
{
	// 초기화. INIT.
	int input = 0;		// 입력 변수. 구구단 수
	int result = 0;		// 출력 변수.
	int i = 0;			// 계산 또는 반복자.


	// 입력
	printf("출력할 구구단은? : ");
	scanf("%d", &input);

	// 반복
	for( i = 1; i < 10  ; i++ )
	{
		// 계산
		result = input * i;		// 결과값.

		// 출력
		printf("%d x %d = %d\n", input, i, result);
	}

	return 0;
}
*/

//-------------------------------------------------------------
/*
// 반복문 = while

#include <stdio.h>

int main()
{
	int i = 0;

	//while (1)   // 참/거짓  = 무한 반복
	//{
	//	printf("반복 %d\n", i);
	//	i++;
	//}

	while (i < 10)
	{
		printf("반복 %d\n", i);
		i++;
	}

	return 0;
}
*/
/*
//---------------------------------------

// 구구단..

#include <stdio.h>

int main()
{
	int i = 0;
	int input = 0;		// 입력...

	// 입력
	scanf("%d", &input);

	while (i < 10)
	{
		printf("%d x %d = %d \n", input, i, input * i);
		i++;
	}

	return 0;
}
*/

//-------------------------------------------------------------
/*
// 반복문 = do while

#include <stdio.h>

int main()
{
	int i = 0;
	int input = 0;		// 입력...

	// 입력
	scanf("%d", &input);


	// 무조건 한번은 나오도록  ? ?
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);
	printf("%d x %d = %d \n", input, i, input * i);


	while (i < 0)
	{
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		i++;
	}


	do
	{
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		printf("%d x %d = %d \n", input, i, input * i);
		i++;
	} while ((i > 0) || (i < 5) );

	return 0;
}
*/