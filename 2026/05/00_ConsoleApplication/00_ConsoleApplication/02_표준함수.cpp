/*
// 기본 함수 (printf) : 출력 함수

#include <stdio.h>

int main()
{
	printf("abcdefg");
	printf("abcdefg");

	printf("abcdefg\n");
	printf("abcdefg\n");

	// 이스케이프 시퀀스(escape sequence)
	// \'	// 작은 따옴표
	// \"	// 큰 따옴표
	// \?	// 물음표
	// \\	// 백슬래시
	// \a	// 경고음 발생
	// \b	// 백 스페이스
	// \n	// 줄 바꿈
	// \t	// 수평 탭
	// \v	// 수직 탭 (프린터로만 출력 될때 사용)
	// \f	// 폼피드 (프린터로만 출력 될때 사용)

	printf(" 언어에 사용하는 \"특수 문자 \" 여러가지 가 있음.\n");
	printf("\t문장의 탭\t 슬러시 출력\\ 퍼센트 출력 100%%\n\n");

	// 서식지정자 (format Specifier)
	// %c	// 하나의 문자
	// %s	// 문자열
	// %d	// 부호있는 10진 정수
	// %i	// 부호있는 10진 정수
	// %f	// 고정 소수점으로 표현한 실수(소수점 6자리까지)
	// %o	// 부호 없는 8진 정수
	// %u	// 부호 없는 10진 정수
	// %x	// 부호 없는 16진 정수(소문자 사용)
	// %X	// 부호 없는 16진 정수(대문자 사용)
	// %e	// 부동 소수점으로 표현한 실수 (e-표기법)
	// %E	// 부동 소수점으로 표현한 실수 (E-표기법)
	// %g	// 값에 따라 %f 나 %e 를 사용함.
	// %G	// 값에 따라 %f 나 %E 를 사용함.
	// %%	// 퍼센트(%) 기호 출력

	printf("%c\n", 'a');			//	문자
	printf("%s\n", "문자열");		//	문자열

	printf("%f\n", 0.123456);
	printf("%f\n", 0.123456789);	//	소수점 6자리만.반올림

	printf("%o\n", 123);			//	8진 정수
	printf("%x\n", 123);			//	16진 정수

	printf("%g\n", 0.001234);		//	값에 따라 %f, %e
	printf("%g\n", 0.00001234);		//	값에 따라 %f, %e
	printf("%G\n", 0.000001234);	//	값에 따라 %f, %E


	return 0;
}

// 결과

abcdefgabcdefgabcdefg
abcdefg
언어에 사용하는 "특수 문자 " 여러가지 가 있음.
문장의 탭        슬러시 출력\ 퍼센트 출력 100 %

a
문자열
0.123456
0.123457
173
7b
0.001234
1.234e-05
1.234E-06
*/

/*
// 기본 함수 (scanf) : 입력 함수

#include <stdio.h>

#define _CRT_SECURE_NO_WARNINGS

int main()
{
	//// 함수 원형
	//int scanf(char const* const _Format, ...);

	int num01;
	int num02;

	printf("첫번째 정수를 입력해 주세요 : ");
	scanf_s("%d", &num01);		// &는 주소값 : 포인터 설명떄 하자.

	printf("두번째 정수를 입력해 주세요 : ");
	scanf_s("%d", &num02);		

	//scanf_s -> 보안이 포함됨 함수.사이즈도 적용해야함.

	printf("입력한 두 정수위 합은 %d 입니다", num01 + num02);

	return 0;
}
*/