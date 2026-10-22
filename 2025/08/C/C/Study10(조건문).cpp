/*
// 조건문!!!

#include <iostream>

int main()
{
	// 참   / 거짓
	// true / false
	// 1    / 0

	// if ( 조건 체크 )
	// {
	// 	 참이면 안쪽 진행..
	// }
	// 거짓이면 바깥 진행.

	int num = 0;

	printf("아무숫자나 입력해 주세요 : ");
	scanf_s("%d", &num);

	//if (num > 100)
	//{
	//	printf("num는 100보다 큽니다. \n\n");
	//}

	//if (num > 90)
	//{
	//	printf("num는 90보다 큽니다. \n\n");
	//}

	//if (num > 80)  //	if (80 < num)  같은것..
	//{
	//	printf("num는 80보다 큽니다. \n\n");
	//}

	if (num > 70)
	{
		printf("num는 70보다 큽니다. \n\n");

		if (num > 80)
		{
			printf("num는 80보다 큽니다. \n\n");

			if (num > 90)
			{
				printf("num는 90보다 큽니다. \n\n");

				if (num > 100)
				{
					printf("num는 100보다 큽니다. \n\n");
				}
			}
		}
	}

	return 0;
}
*/

/*
//--------------------------------------------
// 단일 조건..

#include <iostream>

int main()
{
	int num = 0;

	printf("아무숫자나 입력해 주세요 : ");
	scanf_s("%d", &num);

	if (100 < num)
	{
		printf("num는 100보다 큽니다. \n\n");
	}
	else	
	{
		if (100 == num)
		{
			printf("num는 100과 같습니다. \n\n");
		}
		else
		{
			printf("num는 100보다 작습니다. \n\n");
		}
	}

	return 0;
}
*/

/* 
//--------------------------------------------
// 다항 조건

#include <iostream>

int main()
{
	int num = 0;

	printf("아무숫자나 입력해 주세요 : ");
	scanf_s("%d", &num);

	if (100 < num)
	{
		printf("num는 100보다 큽니다. \n\n");
	}
	else if (100 == num)
	{
		printf("num는 100과 같습니다. \n\n");
	}
	else
	{
		printf("num는 100보다 작습니다. \n\n");
	}

	return 0;
}
*/

/*
//--------------------------------------------
// 가장 간단한 반복 플레이.

#include <iostream>

int main()
{
	int num = 0;

	int exit = true;   // 1 / 0

	while (exit)
	{
		printf("아무숫자나 입력해 주세요 (종료하려면 999입력): ");
		scanf_s("%d", &num);

		if (100 < num)
		{
			printf("num는 100보다 큽니다. \n\n");
		}
		else if (100 == num)
		{
			printf("num는 100과 같습니다. \n\n");
		}
		else
		{
			printf("num는 100보다 작습니다. \n\n");
		}

		//나가기
		if (num == 999)	// 반복 루프 종료!!
		{
			exit = 0;  // false
		}
	}

	return 0;
}
*/

/*
// 실습!!

// 홀짝 판별하기.
#include <iostream>

int main()
{
	int num = 0;
	printf("숫자를 입력해 주세요: ");
	scanf_s("%d", &num);

	// 조건문
	if( (num % 2) == 0 )  // 짝수라면..
	{
		printf("입력받은 수는 짝수 입니다.\n");
	}
	else    // 홀수!!
	{
		printf("입력받은 수는 홀수 입니다.\n");
	}

	return 0;
}
*/

/*
// 두가지 조건 동시에 판별하기..
#include <iostream>

int main()
{
	int num = 0;
	printf("정수를 입력해 주세요: ");
	scanf_s("%d", &num);

	// 조건문
//	if (  (num > 10) && ((num % 2) == 0)  )
	if ( num > 10 && num % 2 == 0)		// 10보다 크고, 짝수라면..
	{
		printf("%d 은 10보다 크고, 짝수 입니다.\n",num);
	}
	else if (num > 10 && num % 2 == 1)  // 10보다 크고, 홀수라면..
	{
		printf("%d 은 10보다 크고, 홀수 입니다.\n", num);
	}
	else if (num < 10 && num % 2 == 0)  // 10보다 작고, 짝수라면..
	{
		printf("%d 은 10보다 작고, 짝수 입니다.\n", num);
	}
	else if (num < 10 && num % 2 == 1)  // 10보다 작고, 홀수라면..
	{
		printf("%d 은 10보다 작고, 홀수 입니다.\n", num);
	}

	return 0;
}
*/
//------------------------------------------------------------
/*
#include <iostream>

int main()
{
	int num = 0;
	printf("정수를 입력해 주세요: ");
	scanf_s("%d", &num);

	// 조건문
//	if (  (num > 10) && ((num % 2) == 0)  )
	if (num > 10 && num % 2 == 0)		// 10보다 크고, 짝수라면..
	{
		printf("%d 은 10보다 크고, 짝수 입니다.\n", num);
	}
	else if (num > 10)					// 10보다 크고, 홀수라면..
	{
		printf("%d 은 10보다 크고, 홀수 입니다.\n", num);
	}
	else if (num % 2 == 0)				// 10보다 작고, 짝수라면..
	{
		printf("%d 은 10보다 작고, 짝수 입니다.\n", num);
	}
	else								// 10보다 작고, 홀수라면..
	{
		printf("%d 은 10보다 작고, 홀수 입니다.\n", num);
	}

	return 0;
}
*/
/*
//------------------------------------------------------------
// break; continue  (반복문 + 조건문 에서 사용)

#include <iostream>

int main()
{
	int i = 0;
	int num = 0;

	num = 5;

	for (i = 0; i < 10; i++)
	{
		printf("%d ", i);

		if (i == num)
		{
			break;
			printf("반복문을 빠져나감!!\n");
		}
	}

	return 0;
}
*/
//------------------------------------------
/*

#include <iostream>

int main()
{
	int i = 0;
	int num = 0;

	num = 5;

	while(1)
	{
		printf("%d ", i);

		if (i == num)
		{
			printf("break; 전 : 반복문을 빠져나감!!\n");
			break;
			printf("break; 후 : 반복문을 빠져나감!!\n");
		}

		i++;
	}

	return 0;
}
*/
/*
//------------------------------------------
// continue : 아래 코드를 생략하고 다음 반복을 실행해라..

#include <iostream>

int main()
{
	for (int i = 0; i < 30; i++)
	{
		if (i % 2 == 0)   // 짝수..
		{
			continue;
		}

		printf(" %d \n", i);
	}

	return 0;
}


//------------------------------------------
// switch문..

// switch (switch_on)
// {
// default:
//	break;
// }

switch (기준값)
{
case 비교값1:
	기준값과 비교값1이 같을때 실행
	break;
case 비교값2:
	기준값과 비교값2이 같을때 실행
	break;
default:
	기준값과 비교값들이 같지 않을 때 실행
	break;
}



#include <iostream>

int main()
{
	// 단수
	int a, b, c, d, e;

	if (a == 0) {}
	if (b == 0) {}
	if (c == 0) {}
	if (d == 0) {}
	if (e == 0) {}

	// 복수
	int arr[5] = {};

	if (arr[0] == 0) {}
	if (arr[1] == 289) {}
	if (arr[2] == 3300) {}
	if (arr[3] == -15) {}
	if (arr[4] == 10) {}

	// 결국
	if (arr[0] == 0) {}
	else if (arr[1] == 289) {}
	else if (arr[2] == 3300) {}

	// --?  = switch를 개발? 정의.!!

	return 0;
}
*/

/*
#include <iostream>

int main()
{
	int input = 0;
	printf(" 1 ~ 5 사이의 값을 입력해 주세요: ");
	scanf_s("%d", &input);

	switch (input)
	{
	case 1:
		printf(" 1 의 값이 입력 되었습니다.\n");
		break;
	case 2:
		printf(" 2 의 값이 입력 되었습니다.\n");
		break;
	case 3:
		printf(" 3 의 값이 입력 되었습니다.\n");
		break;
	case 4:
		printf(" 4 의 값이 입력 되었습니다.\n");
		break;
	case 5:
		printf(" 5 의 값이 입력 되었습니다.\n");
		break;
	default:
		printf(" 범위를 벗어난 값이 입력 되었습니다.\n");
		break;
	}

	return 0;
}
*/

/*
#include <iostream>

int main()
{
	int input = 0;
	printf(" 1 ~ 5 사이의 값을 입력해 주세요: ");
	scanf_s("%d", &input);

	switch (input)
	{
	case 1:
		{
			printf(" 1 의 값이 입력 되었습니다.\n");
		}
		break;
	case 2:
		{	
			printf(" 2 의 값이 입력 되었습니다.\n");
			printf(" 2 의 값이 입력 되었습니다.\n");
		}
		break;
	case 3:
		{
			printf(" 3 의 값이 입력 되었습니다.\n");
			printf(" 3 의 값이 입력 되었습니다.\n");
			printf(" 3 의 값이 입력 되었습니다.\n");
		}
		break;
	case 4:
		{
			printf(" 4 의 값이 입력 되었습니다.\n");
			printf(" 4 의 값이 입력 되었습니다.\n");
			printf(" 4 의 값이 입력 되었습니다.\n");
			printf(" 4 의 값이 입력 되었습니다.\n");
		}
		break;
	case 5:
		{
			printf(" 5 의 값이 입력 되었습니다.\n");
			printf(" 5 의 값이 입력 되었습니다.\n");
			printf(" 5 의 값이 입력 되었습니다.\n");
			printf(" 5 의 값이 입력 되었습니다.\n");
			printf(" 5 의 값이 입력 되었습니다.\n");
		}
		break;
	default:
		printf(" 범위를 벗어난 값이 입력 되었습니다.\n");
		break;
	}

	return 0;
}
*/

/*
#include <iostream>

int main()
{
	int input = 0;
	printf(" 1 ~ 5 사이의 값을 입력해 주세요: ");
	scanf_s("%d", &input);

	switch (input)
	{
	case 1:
		printf(" 1 의 값이 입력 되었습니다.\n");
	case 2:
		printf(" 2 의 값이 입력 되었습니다.\n");
		printf(" 2 의 값이 입력 되었습니다.\n");
	case 3:
		printf(" 3 의 값이 입력 되었습니다.\n");
		printf(" 3 의 값이 입력 되었습니다.\n");
		printf(" 3 의 값이 입력 되었습니다.\n");
		break;
	case 4:
		printf(" 4 의 값이 입력 되었습니다.\n");
		printf(" 4 의 값이 입력 되었습니다.\n");
		printf(" 4 의 값이 입력 되었습니다.\n");
		printf(" 4 의 값이 입력 되었습니다.\n");
	case 5:
		printf(" 5 의 값이 입력 되었습니다.\n");
		printf(" 5 의 값이 입력 되었습니다.\n");
		printf(" 5 의 값이 입력 되었습니다.\n");
		printf(" 5 의 값이 입력 되었습니다.\n");
		printf(" 5 의 값이 입력 되었습니다.\n");
		break;
	default:
		printf(" 범위를 벗어난 값이 입력 되었습니다.\n");
		break;
	}

	return 0;
}
*/

//-------------------------------------------------------

/*
#include <iostream>

int main()
{
	int input = 0;
	printf(" 평균학점을 입력해 주세요: ");
	scanf_s("%d", &input);

	switch (input)
	{
	case 10:
	case 9:
	case 8:
	case 7:
		printf("학점은 A입니다.\n");
		break;
	case 6:
	case 5:
	case 4:
		printf("학점은 B입니다.\n");
		break;
	case 3:
	case 2:
	case 1:
	case 0:
		printf("학점은 C입니다.\n");
		break;
	default:
		printf(" 범위를 벗어난 값이 입력 되었습니다.\n");
		break;
	}

	return 0;
}
*/