/*
// 제어문

// 1. 조건문
// 2. 반복문
// 3. 기타 제어문

//-------------------------------------------------------------------
// 1. 조건문 (conditional statements)

- if
- if / else
- if / else if / else
- switch

	if(조건식)
	{
		조건식의 결과가 참일때!!
	}


*/

/*
#include <stdio.h>
int main()
{
	int num = 3;

	if (num < 5)
	{
		printf("입력된 수는 5보다 작음.\n");
	}

	if (num == 5)
	{
		printf("입력된 수 5임.\n");
	}

	if (num > 5)
	{
		printf("입력된 수는 5보다 큼.\n");
	}

	return 0;
}
*/

/*
#include <stdio.h>
int main()
{
	int num = 7;

	if (num < 5)
	{
		printf("입력된 수는 5보다 작음.\n");
	}
	else
	{
		if (num == 5)
		{
			printf("입력된 수 5임.\n");
		}
		else
		{
			printf("입력된 수는 5보다 큼.\n");
		}
	}

	return 0;
}
*/

/*
#include <stdio.h>
int main()
{
	int num = 5;

	if (num < 5)
	{
		printf("입력된 수는 5보다 작음.\n");
	}
	else if (num == 5)
	{
		printf("입력된 수 5임.\n");
	}
	else
	{
		printf("입력된 수는 5보다 큼.\n");
	}	

	return 0;
}
*/

/*
#include <stdio.h>
int main()
{

	//switch (조건값)
	//{
	//	case 값1:
	//		break;
	//	case 값2:
	//		break;
	//	default:
	//		break;
	//}

	int num = 3;

	switch (num)
	{
		case 1:
			printf("입력된 수 1임.\n");
			break;
		case 2:
			printf("입력된 수 2임.\n");
			break;
		case 3:
			printf("입력된 수 3임.\n");
			break;
		case 4:
			printf("입력된 수 4임.\n");
			break;
		case 5:
			printf("입력된 수 5임.\n");
			break;
		default:
			printf("1 ~ 5 사이의 값을 입력해 주세요.\n");
			break;
	}

	return 0;
}
*/

/*
#include <stdio.h>
int main()
{

	int num = 3;

	switch (num)
	{
		case 10:
		case 9:
		case 8:
		case 7:
			printf("A학점 입니다.\n");
			break;
		case 6:
		case 5:
		case 4:
			printf("B학점 입니다.\n");
			break;
		case 3:
		case 2:
		case 1:
			printf("C학점 입니다.\n");
			break;
		case 0:
			printf("F학점 입니다.\n");
			break;
		
		default:
			printf("1 ~ 10 사이의 값을 입력해 주세요.\n");
			break;
	}

	return 0;
}
*/