/*
// 제어문

// 1. 조건문
// 2. 반복문
// 3. 기타 제어문


// 루프의 제어!!!

continue;
break;
goto;  // 쓰면 안됨.

*/

/*
//-------------------------
// continue 문

#include <stdio.h>

int main()
{
	int num = 3;

	for (int i = 0; i <= 100; i++)
	{
		if (i % num == 0)
		{
			continue;		// skip 기능!!
		}
		printf("%d ", i);
	}
	return 0;
}

// 결과
1 2 4 5 7 8 10 11 13 14 16 17 19 20 22 23 25 26 28 29 31 32 34 35 37 38 40 41 43 44 46 47 49 50 52 53 55 56 58 59 61 62 64 65 67 68 70 71 73 74 76 77 79 80 82 83 85 86 88 89 91 92 94 95 97 98 100
*/

/*
//-------------------------
// break 문

#include <stdio.h>

int main()
{
	int start_num = 1;
	int end_num = 10;
	int sum = 0;

	while (1)
	{
		sum += start_num;

		printf("%d ", sum);

		if (start_num == end_num)
		{
			break;
		}

		start_num++;
	}

	return 0;
}

// 결과 : 1부터 10까지 더한 값 = 55
1 3 6 10 15 21 28 36 45 55
*/

/*
//-------------------------
// goto 문

// 프로그램의 흐름을 지정된 레이블(label)로 무조건 변경 시키는 명령문.

#include <stdio.h>

int main()
{
	int start_num = 1;
	int end_num = 10;
	int sum = 0;

start:

	while (1)
	{
		sum += start_num;
		
		printf("%d ", sum);

		goto label;

		if (start_num == end_num)
		{
			break;
		}

		start_num++;
	}

label:

	goto start;

	return 0;
}
*/