
//  매크로 함수 (funtion-like macro)  -> 장점: 컴파일 속도가 빠름

/*
// 원형
#define 함수이름(인자)  치환할것

c = a * b;
c = a + b;

int square(int a, int b)
{
	//int c = a * b;
	//return c;

	return a * b;
}
*/

/*
#include <stdio.h>

int square(int a, int b)
{
	return a * b;
}

int square2(int a)
{
	return a * a;
}

int main()
{
	printf(" square(3,2) : %d\n", square(3, 2));
	printf(" square2(3) : %d\n", square2(3));

	return 0;
}
*/
//---------------------
/*
#include <stdio.h>

#define square3(x) x*x

int square(int a, int b)
{
	return a * b;
}

int square2(int a)
{
	return a * a;
}

int main()
{
	printf(" square(3,2) : %d\n", square(3, 2));
	printf(" square2(3) : %d\n", square2(3));

	printf(" square3(3) : %d\n", square3(3));
	printf(" square3(3) : %d\n", 3*3);			//	위와 같은거.. ==> 문장 교체!!! 속도가 빠름.

	return 0;
}
*/

//---------------------------
/*
#include <stdio.h>

#define square3(x) x*x
#define square4(x) (x)*(x)		// 어찌보면 해결책..!!

#define SUB(X,Y) X-Y
#define PRT(X) printf("계산결과는 %d입니다.\n", X)

int square(int a, int b)
{
	return a * b;
}

int square2(int a)
{
	return a * a;
}

int main()
{
	printf(" square(3,2) : %d\n", square(3, 2));
	printf(" square2(3) : %d\n", square2(3));

	printf(" square3(3) : %d\n", square3(3));
	printf(" square3(3) : %d\n", 3 * 3);			//	위와 같은거.. ==> 문장 교체!!! 속도가 빠름.

	//-----------------------------------------------

	printf(" square3(3 + 1) : %d\n", square3(3 + 1));   // 16이 나오길 기대 하지만..  ? 왜 7이지?
	printf(" square3(3 + 1) : %d\n", 3 + 1 * 3 + 1);	//	3 + 1 * 3 + 1 = 7 !!!!

	printf(" square4(3 + 1) : %d\n", square4(3 + 1));	//	16 정답!!
	printf(" square4(3 + 1) : %d\n", (3 + 1) * (3 + 1));// (3 + 1) * (3 + 1)

	PRT(square4(3 + 1));

	return 0;
}


// 장점
1. 매크로 함수는 단순치환만을 해주므로, 인수 타입을 신경쓰지 않음.
2. 매크로 함수를 사용하면 여러개의 명령문을 동시에 포함 가능.
3. 함수 호출에 의한 성능저하가 일어나지 않음, 프로그램의 실행속도가 향상.

// 단점
1. 정확한 원하는 결과를 얻는 복잡한 매크로 함수 구현은 어렵다.
2. 매크로 함수의 크기가 증가하면 사용되는 괄호가 많아져서 가독성이 오히려 떨어진다.

==> 간단한 함수만 대처하자..!!!
*/

/*
// 추가 (#연산자)
#include <stdio.h>
#define SQR(X) printf(""#X"의 제곱은 %d입니다.\n", ((X)*(X)))

int main()
{
	int x = 5;

	SQR(x);
	SQR(3+4);

	return 0;
}

// 출력:
// x의 제곱은 25입니다.
// 3 + 4의 제곱은 49입니다.
*/

/*
// 추가 (##연산자) - 변수의 이름을 동적으로 작성한다(?)
#include <stdio.h>
#define XN(n) x##n

int main()
{
	int XN(1) = 10;   // x1
	int XN(2) = 20;

	printf("x1에 저장된 값은 %d 입니다.\n", x1);
	printf("x2에 저장된 값은 %d 입니다.\n", x2);

	return 0;
}
*/

/*
// 시간관련 define.

#include <stdio.h>

// __DATE__		//	날짜를 mm dd yyyy
// __TIME__		//	시간을 hh:mm:ss
// __FILE__		//	현재 소스파일의 경로 & 이름을 나타내는 문자열.
// __LINE__		//	처리중인 라인 번호를 나타내는 문자열.
// __STDC_HOSTED__	//	호스트 환경이면 : 1, 아니면 : 0

int main()
{
	printf("현재 날짜는 : %s\n", __DATE__);
	printf("현재 시간은 : %s\n", __TIME__);
	printf("소스파일에서 처리중인 라인 번호 : %d\n", __LINE__);
	printf("호스트인가? : %d\n", __STDC_HOSTED__);

	return 0;
}
*/

//----------------------------------------------------------------
// 인라인 함수

// 매크로 함수의 경우 괄호를 제대로 쓰지않아 에러나는 경우가 많이 발생, 디버깅하기가 어려움.
/*
#include <stdio.h>

int square(int a)
{
	return a * a;
}

int main()
{
	printf(" square(3 + 1) : %d\n", square(3 + 1));

	return 0;
}
*/

//-----------------------------

/*
#include <stdio.h>

__inline int square(int a)    // 인라인은 컴파일러에 따라 다를수 있다.
{
	return a * a;
}

int main()
{
	printf(" square(3 + 1) : %d\n", square(3 + 1));

	return 0;
}

//-----------------------------
// 가정...

#include <stdio.h>

__inline int square(int a)
{
	return a * a;
}

int main()
{
	printf(" square(3 + 1) : %d\n", square(3 + 1){ return a * a; });   // 논리 가정..

	return 0;
}
*/