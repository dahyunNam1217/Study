
// 변수의 접근 범위

// 지역 변수(local variable), 전역 변수 (global variable), 정적 변수 (static variable)

/*
// 전역변수

#include <stdio.h>

int global;		//	모든 전역변수는 정의 시 자동으로 0으로 초기화 됨.
				//	지역 변수와 달리 데이터 영역에 할당 된다.

int funtion()
{
	global++;
	return 0;
}

int main()
{
	global = 10;
	funtion();
	printf("%d\n", global);

	return 0;
}
*/


//  변수의 생존 기간.

// 일반적으로 정의된 변수들은 정의된 지역을 빠져 나갈때 파괴된다.  { } 영역을 벗어날때 사라진다.

/*
#include <stdio.h>

int* funtion()
{
	// int a = 2;			//	지역을 나가면 파괴되는 변수.
	static int a = 2;		//	지역을 나가도 파괴되지 않는 변수.
	return &a;
}

int main()
{
	int* pa = funtion();
	printf("%d\n", *pa);
	return 0;
}
*/