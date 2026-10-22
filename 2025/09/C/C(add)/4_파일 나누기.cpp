/*
C언어 : 헤더파일 (파일네임.h)    소스 파일 (파일네임.c)

C++언어 : 헤더파일(파일네임.hpp)    소스 파일(파일네임.cpp)
		  헤더파일(파일네임.h)      소스 파일(파일네임.cpp)   // 우선!!
	      헤더파일(파일네임)        소스 파일(파일네임.cpp)

	   // 헤더파일 ( 정의 )            소스파일 ( 구현  )
*/
/*

//#include <stdio.h>
#include "4_파일 나누기.h"
//#include "1_파일입출력.cpp"   // 가능은 하다!!   

//// 문장 비교 함수 --> .h로 이사..
//char compare(char* str1, char* str2); 

int main()
{
	char str1[20];
	char str2[20];

	scanf_s("%s", str1, sizeof(str1));
	scanf_s("%s", str2, sizeof(str2));

	if (compare(str1, str2))
	{
		printf(" %s 와 %s 는 같은 문장입니다.\n", str1, str2);
	}
	else
	{
		printf(" %s 와 %s 는 다른 문장입니다.\n", str1, str2);
	}

	return 0;
}

// 같은 문장이면 1을 반환, 다르면 0을 반환
char compare(char* str1, char* str2)
{
	while (*str1)
	{
		if (*str1 != *str2)
		{
			return 0;
		}

		str1++;
		str2++;
	}

	if (*str2 == '\0')
		return 1;			//	끝이 같은 문장이다.

	return 0;
}
*/