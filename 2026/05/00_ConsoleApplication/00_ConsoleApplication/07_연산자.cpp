/*
// 연산자(operator)

//================================
// 산술 연산자(arithmetic operator)

+ : 더하기
- : 빼기
* : 곱하기
/ : 나누기
% : 나머지값
*/

/*
#include <stdio.h>

int main()
{
	int num01 = 10;
	int num02 = 4;

	printf("%d\n", num01 + num02);
	printf("%d\n", num01 - num02);
	printf("%d\n", num01 * num02);
	printf("%d\n", num01 / num02);
	printf("%d\n", num01 % num02);	

	return 0;
}

// 결과.
14
6
40
2
2
*/

/*
//================================
// 대입 연산자(assignment operator)

= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 대입함.
+= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 더한후 그결과값을 왼쪽의 피연산자에 대입함.
-= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 뺀 후 그결과값을 왼쪽의 피연산자에 대입함.
*= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 곱한후 그결과값을 왼쪽의 피연산자에 대입함.
/= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 나눈후 그결과값을 왼쪽의 피연산자에 대입함.
%= : 왼쪽의 피연산자에 대해 오른쪽의 피연산자를 나머지를 구한후 그결과값을 왼쪽의 피연산자에 대입함.
*/

/*
#include <stdio.h>
int main()
{
	int num01 = 7;
	int num02 = 7;
	int num03 = 7;

	num01 = num01 - 5;
	num02 -= 5;
	num03 =- 5;		// 인텔리센스.

	printf("%d\n", num01);
	printf("%d\n", num02);
	printf("%d\n", num03);

	return 0;
}

// 결과
2
2
- 5
*/

//=============================================
// 증감 연산자(increment and decrement operator)

// ++		//	1씩 증가
// --		//	1씩 감소

// 전위  ++x,  --x;
// 후위  x++,  x--;

/*
#include <stdio.h>
int main()
{
	int num01 = 7;
	int num02 = 7;
	int result01, result02;

	result01 = (++num01) - 5;
	result02 = (num02++) - 5;

	printf("result01 = %d , num01 = %d\n", result01, num01);
	printf("result02 = %d , num02 = %d\n", result02, num02);

	return 0;
}
// 결과
result01 = 3, num01 = 8
result02 = 2, num02 = 8
*/

/*
#include <stdio.h>
int main()
{
	int num01 = 7;
	int num02 = 7;
	int result01, result02;

	//result01 = (++num01) - 5;
	//result02 = (num02++) - 5;

	num01 = num01 + 1;
	result01 = num01 - 5;

	result02 = num02 - 5;
	num02 = num02 + 1;

	printf("result01 = %d , num01 = %d\n", result01, num01);
	printf("result02 = %d , num02 = %d\n", result02, num02);

	return 0;
}
// 결과
result01 = 3, num01 = 8
result02 = 2, num02 = 8
*/

/*
//=============================================
// 비교 연산자(comparison operator)

==
!=
>
<
>=
<=
*/

/*
#include <stdio.h>
int main()
{
	int num01 = 3;
	int num02 = 7;

	printf("%d\n", num01 == num02);		// 참 = 1 (true) , 거짓 = 0 (false)
	printf("%d\n", num01 != num02);

	return 0;
}
// 결과
0
1
*/

/*
//=============================================
// 논리 연산자(logical operator)

#include <stdio.h>
int main()
{
	int num01 = 3;
	int num02 = -7;
	int result01, result02;

	result01 = (num01 > 0) && (num01 < 5);
	result02 = (num02 < 0) || (num02 > 10);

	printf("%d\n", result01);	// 1	  // 참 = 1 (true) , 거짓 = 0 (false)
	printf("%d\n", result02);   // 1
	printf("%d\n", !result02);  // 0
 
	return 0;
}
*/

/*
//=============================================
// 비트 연산자(bitwise operator)

#include <stdio.h>
int main()
{
	// 비트 연산자 종류 ( &, |, ^, ~, <<, >> )

	int num01 = 15;
	int num02 = 8;

	printf("%d\n", ~num01);			// -16
	printf("%d\n", num02 << 1);		//  16   //	곱하기 2
	printf("%d\n", num02 >> 1);		//  4    //	나누기 2

	return 0;
}
*/

//====================================================================================

/*
//=============================================
// 기타 연산자
//=============================================
// 삼항 연산자(ternary operator)

#include <stdio.h>
int main()
{
	int num01 = 15;
	int num02 = 8;
	int result = 0;

	// 조건식 ? 반환값1 : 반환값2

	result = (num01 > num02) ? num01 : num02;

	printf("%d\n", result);		// 15

	return 0;
}
*/

/*
//=============================================
// 쉼표 연산자
#include <stdio.h>
int main()
{
	//int num01 = 15;
	//int num02 = 8;
	//int result = 0;

	int num01 = 15, num02 = 8, result = 0;

	printf("%d ", num01);
	printf("%d ", num02);
	printf("%d\n", result);

	printf("%d %d %d\n", num01, num02, result);

	return 0;
}
*/

/*
//=============================================
// sizeof 연산자

#include <stdio.h>
int main()
{
	int num01 = 15;
	int num02 = 8;
	int result = 0;

	// 조건식 ? 반환값1 : 반환값2

	result = (num01 > num02) ? num01 : num02;

	printf("%d\n", sizeof(result));		// 메모리 사이즈 값 : 4

	return 0;
}



//=============================================
// 포인터 연산자

1. 주소 연산자 (&) : 변수의 이름앞에 사용하여, 해당 변수의 주소값을 반환.
2. 참조 연산자 (*) : 포인터의 이름이나 주소앞에 사용. 포인터가 가리키는 주소의 저장된 값을 반환.  

==> 포인터 부분에서 후술.

*/