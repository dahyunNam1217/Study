
// 전처리 구문 (# 친구들)

/*
#include
#define
#ifdef DEBUG

#endif // DEBUG
#else
#pragma (뒤에서 설명)

// 선행처리(preprocess)

1. 선행처리문은 선행처리 문자(#)으로 시작한다.
2. 코드내에서 하나의 라인을 차지한다.줄바꿈 인정 안함!!선행처리문 뒤에 C언어 코드를 병행 사용 불가.
3. 선행 처리문은 맨뒤에 세미콜론(;)을 붙이지 않는다.
4. 선행 처리문은 소스 파일 어디에도 사용 가능 하지만, 위치한 곳에서 부터 파일의 끝까지만 영향을 미친다.( .h + .cpp 같은 영역)
*/

/*
#include <stdio.h>

//const float PI = 3.14f;	
#define PI 3.14
#define VAR 10
#define ONE 1
#define TWO 2
#define TWOTWO 22		// 사람이 보기에 확실한 이름지정 사용. = (사전적)정의하다.

// 프로그래머
int main()
{
	char arr[VAR] = "hi";
	printf("%s\n", arr);
	return 0;
}
// 컴파일러
int main()
{
	char arr[10] = "hi";
	printf("%s\n", arr);
	return 0;
}
*/


// #ifdef, endif

// A = PC
// B = MOBILE

// ANDROID
// APPLE(IOS)
// UNIX

// KOR
// JPN
// EN
// CHI

/*
// A 버전
#include <stdio.h>

int main()
{
	printf("AAAA \n");

	printf("PC \n");
	return 0;
}


// B 버전
#include <stdio.h>

int main()
{
	printf("BBBB \n");

	printf("All \n");

	return 0;
}
*/

/*
// A 버전 + B 버전
#include <stdio.h>

//#define A
#define B
//#define PC

int main()
{
#ifdef A
	printf("AAAA \n");
#endif // A

#ifdef B
	printf("BBBB \n");
#endif // B

#ifdef PC
	printf("PC \n");
#else
	printf("All \n");
#endif

#ifndef UNIX
	printf("play \n");
#endif // !UNIX

	return 0;
}
*/

// #pragma once    // 헤더파일의 내용이 중복으로 포함되는것을 막는 기능.

https://learn.microsoft.com/ko-kr/cpp/preprocessor/warning?view=msvc-170

// #pragma pack	// 컴파일하기 좋은 바이트 단위를 조절하는 기능.(컴파일러마다 다름..)

/*
#include <stdio.h>

struct Weird    //이상한.. 기이한..
{
	char arr[2];		//	2바이트
	int i;				//	4바이트
};

int main()
{
	struct Weird a;
	printf("a구조체의 사이즈는 : %d", sizeof(a));   // 8바이트??  컴파일러가 4바이트 단위로 처리하기 편해서 지맘대로 4바이트로 절삭.
	return 0;
}
*/

/*
#include <stdio.h>

#pragma pack(1)  // 1,2,4,8,16 등이 올 수 있다.

struct Weird    //이상한.. 기이한..
{
	char arr[2];		//	2바이트
	int i;				//	4바이트
};

int main()
{
	struct Weird a;
	printf("a구조체의 사이즈는 : %d", sizeof(a));   // 8바이트??  컴파일러가 4바이트 단위로 처리하기 편해서 지맘대로 4바이트로 절삭.
	return 0;
}
*/