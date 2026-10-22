/*
// 문자 출력

#include <stdio.h>

int main()
{
	char ch = 'a';

	printf("%d\n", ch);	//	숫자! a와 매칭되는 97

	printf("%c\n", ch);	//	문자를 출력.

	return 0;
}
*/

/*
// 변수에 여러 글자 담기.

#include <stdio.h>

int main()
{
	char ch[5] = "abcd";

	printf("%d\n", ch);	//	숫자! a와 매칭되는 97 (에러)

	printf("%c\n", ch);	//	문자를 출력. (에러)

	printf("%s\n", ch);	//	여러 문자를 출력.

	return 0;
}
*/
/*
// 문장의 끝

#include <stdio.h>

int main()
{
	//char ch[7] = { 97, 98,  99,  100 };
	//char ch[7] = { 'a', 'b', 'c', 'd', 'e', 'f', 0};
	
	char ch[7] = { 'a', 'b', 'c', 0, 'd', 'e', 'f' };

	// 문장의 끝 : 0, \0, NULL, null

	printf("%s\n", ch);	//	여러 문자를 출력.

	return 0;
}
*/
/*
// 문자 입력 받기.
#include <stdio.h>

int main()
{
	//// 한글자만 입력 받기.
	//char ch;
	//printf("한글자만 입력해 주세요: ");
	//scanf_s("%c", &ch);

	//// 확인
	//printf("%c\n", ch);

	// 여러 문자 입력 받기
	char arrCh[201];
	printf("200자 이내로 입력해 주세요: ");
	//scanf("%s", &arrCh);					// ms입장에서는 비추천.!!
	scanf_s("%s", &arrCh, sizeof(arrCh));   // ms입장에서 보안적으로 추천 !!

	// 확인
	printf("%s\n", arrCh);

	return 0;
}
*/

/*
//=============================================
// 문자열의 길이 구하기

// 1. 30자 이내의 문자열을 입력 받고, 문자열의 길이를 출력하는 프로그램.

// 힌트 : 문자열의 끝에는 NULL(0)이 들어간다는 것을 이용.

#include <stdio.h>

int main()
{
	// 문자열 생성 + 초기화.
	char chArr[30] = {};

	// 입력
	scanf_s("%s", &chArr, sizeof(chArr));

	// 문자열 길이의 값
	int length = 0;

	// 문자열의 길이를 구하는 코드
	for (int i = 0; chArr[i] != 0; i++ )
	{
		length++;
	}

	// 결과값 출력
    printf("문자열의 길이 : %d\n", length);

	return 0;
}

*/