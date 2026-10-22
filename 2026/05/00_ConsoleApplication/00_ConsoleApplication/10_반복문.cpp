/*
// 제어문

// 1. 조건문
// 2. 반복문
// 3. 기타 제어문

//-------------------------------------------------------------------
// 2. 반복문(iteration statements)

1. while
2. do / while
3. for

*/

/*
#include <stdio.h>
#include <stdlib.h>

int main()
{
	int i = 0;
	int num = 500;

	//while (true)
	//{
	//	printf("%d\n", i++);
	//	system("pause");	// 일시중지.. (시스템 명령어)
	//}

	while (i < num)	// 조건 반복
	{
		printf("%d\n", i);
		i++;
	}

	return 0;
}
*/

/*
#include <stdio.h>
#include <stdlib.h>

int main()
{
	int i = 0;
	int num = 500;	

	do	{
		printf("%d\n", i);
		i++;
	} while (i > num);

	return 0;
}
*/

/*
#include <stdio.h>
#include <stdlib.h>

int main()
{
	//for (초기식; // 생략가능. ;은 있어야함.
	//	조건식;  // 생략가능. ;은 있어야함.
	//	증감식)  // 생략가능
	//{
	//	..반복작업
	//}

	int num = 7;

	for (int i = 0; i < num; i++)
	{
		printf("%d 번째 출력\n", i + 1);
	}

	return 0;
}
*/