
// 타입 (Data Type)

// 메모리에 어떻게 저장되고, 프로그램에서 어떻게 처리되는지 명시적으로 알려주는 역할.

// 정수형, 실수형, 문자형

/*
//----------------------------------
// 정수형 타입

#include <stdio.h>

int main()
{
	int num = 2147483647;
	printf("num = %d\n", num);

	num = 2147483648;
	printf("num = %d\n", num);

	num = 3147483647;
	printf("num = %d\n", num);

	return 0;
}

// 결과
num = 2147483647
num = -2147483648
num = -1147483649
*/

/*
//----------------------------------
// 실수형 타입

#include <stdio.h>

int main()
{
	//float num1 = 3.1415926535897932;		// 유효 소수점 6자리 까지만 사용 권장.
	//printf("num1 = %f\n", num1);

	//double num2 = 3.1415926535897932;		// 유효  소수점 15자리 까지만 사용 권장.
	//printf("num2 = %f\n", num2);

	float num1 = 3.1415926535897932;		// 유효 소수점 6자리
	printf("num1 = %.20f\n", num1);			// 20 소수점 자리

	double num2 = 3.1415926535897932;		// 유효  소수점 16자리
	printf("num2 = %.20f\n", num2);			// 20 소수점 자리


	return 0;
}

//num1 = 3.141593		// 기본 6자리.
//num2 = 3.141593

num1 = 3.14159274101257324219		// 소수점 7자리 부터 쓰레기값.
num2 = 3.14159265358979311600		// 소수점 16자리 부터 쓰레기값.	
*/

/*
//----------------------------------
// 문자형 타입

#include <stdio.h>

int main()
{
	char ch = 'a';

	printf(" %c\n", ch);
	printf(" %c\n", 65);	// ASCII 코드값 = 문자값   https://ko.wikipedia.org/wiki/ASCII
	printf(" %c\n", 97);	// ASCII 코드값 = 문자값   https://namu.wiki/w/%EC%95%84%EC%8A%A4%ED%82%A4%20%EC%BD%94%EB%93%9C

	return 0;
}

// 결과
a
A
a
*/