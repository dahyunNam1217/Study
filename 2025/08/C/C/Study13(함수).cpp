/*
// 함수 (fx) funtion

// 특정한 기능을 따로 분리해 놓은것!!

void main()
{

}

int main()   // 메인 함수
{
	return 0;
}

[반환형] [함수명] [매개변수]
{
	호출시에 작동될 함수 내부 코드.
}


[반환형][함수명][매개변수]
int     main   (void);
int     printf (int arr[]);
int     printf (int arr[], int length);

함수의 장점 !!
1. 유비보수 및 가독성 증진.
2. 재활용성 강화.
*/

/*
#include <stdio.h>

int main()
{
	// 선언
	int arr[] = { 1,2,3,4,5 };
	int result = 0;
	int length = sizeof(arr) / sizeof(int);

	// 계산
	for (int i = 0; i < length; i++)
	{
		result += arr[i];
	}

	// 출력
	printf("모든 배열의 합 : %d", result);

	return 0;
}
*/
//--------------------------------------------------------
/*
#include <stdio.h>

int arrayPlus(int _arr[], int _length)
{
	// 지역 변수 선언.
	int _result = 0;

	// 계산
	for (int i = 0; i < _length; i++)
	{
		_result += _arr[i];
	}

	return _result;
}


int main()
{
	// 선언
	int arr[] = { 1,2,3,4,5 };
	int result = 0;
	int length = sizeof(arr) / sizeof(int);

	// 계산 (함수 사용)
	result = arrayPlus(arr, length);

	// 출력
	printf("모든 배열의 합 : %d", result);

	return 0;
}
*/

//--------------------------------------------------------
/*
#include <stdio.h>

int arrayPlus(int arr[], int length)
{
	// 지역 변수 선언.
	int result = 0;

	// 계산
	for (int i = 0; i < length; i++)
	{
		result += arr[i];
	}

	return result;
}

void prints()
{
	printf("==============================\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("| 그냥 단순하게 출력만 하는 놈 |\n");
	printf("==============================\n");
}


int main()
{
	// 선언	
	int result = 0;

	int arr[] = { 1,2,3,4,5 };
	int length = sizeof(arr) / sizeof(int);

	int arr2[] = { 1,2,3,4,5,6,7,8,9,10 };
	int length2 = sizeof(arr2) / sizeof(int);

	// 계산 (함수 사용)
	result = arrayPlus(arr, length);
	printf("arr 배열의 합 : %d\n\n", result);

	prints();

	result = arrayPlus(arr2, length2);
	printf("arr2 배열의 합 : %d\n\n", result);

	prints();

	prints();
	prints();

	return 0;
}
*/

//--------------------------------------------------------
/*
#include <stdio.h>

void func1(void)
{
	printf("반환할 필요가 없고, 인자도 받지 않는 void 함수 입니다.\n");
}

void func2(int num)
{
	printf("반환할 필요가 없고, 받은 인자는 %d 입니다.\n", num);
}

float func3(int num)
{
	printf("받은 인자형과 반환형을 맟춰줄 필요는 없습니다..\n");

	return 3.14 * num;
}

int main()
{
	float result = 0.0f;

	func1();

	func2(2);

	result = func3(2);

	printf("result : %f \n", result);

	return 0;
}
*/


/*
// 함수의 선언의 위치??
#include <stdio.h>

void func1(void);
void func2(int num);
float func3(int num);

int main()
{
	float result = 0.0f;

	func1();

	func2(2);

	result = func3(2);

	printf("result : %f \n", result);

	return 0;
}

void func1(void)
{
	printf("반환할 필요가 없고, 인자도 받지 않는 void 함수 입니다.\n");
}

void func2(int num)
{
	printf("반환할 필요가 없고, 받은 인자는 %d 입니다.\n", num);
}

float func3(int num)
{
	printf("받은 인자형과 반환형을 맟춰줄 필요는 없습니다..\n");

	return 3.14 * num;
}
*/

//---------------------------------------------------------------------
/*
// 함수 생성 지원 (인텔리센스)

#include <stdio.h>

// 1. 마우스 커서를 이름에 가져다 댄다.
// 2. 드라이버 모양이 나온다.
// 3. 눌러서 함수 정의 만들기를 한다.

void func1(void);
void func2(int num);
float func3(int num);
float func4(int num);
float func5(int num);

// 1. 커서를 화살표 키를 이용해서 이름에 가져다 댄다.
// 2. alt + 엔터를 누른다.
// 3. 함수 정의 를 만든다.
// 4. 콘트롤 + - 키를 눌러서 정의 된곳으로 복귀한다.

// 5. F12를 이용해서 함수 선언과 함수 구현부를 오간다.

int main()
{
	float result = 0.0f;

	func1();

	func2(2);

	result = func3(2);

	printf("result : %f \n", result);

	return 0;
}

void func1(void)
{
}

void func2(int num)
{
}

float func3(int num)
{
	return 0.0f;
}

float func4(int num)
{
	return 0.0f;
}

float func5(int num)
{
	return 0.0f;
}
*/
//-------------------------------------
/*
// 실습!!

//  함수 연습

// 두 수의 합을 구하는 함수를 만들어서 사용한후 출력하는 프로그램.

// 1. scanf 사용. 정수 2개 받음.
// 2. 두수의 합을 구하는 함수를 구현
// 3. 입력받은 값들을 함수로 넘기고
// 4. 두 수의 합을 구해 반환한다.
// 5. 함수의 변환값은 result 변수에 저장한다.
// 6. 반환받은 값(result)를 출력한다.

#include <stdio.h>

// 함수 선언
//int sumNumbers(int, int);				// 컴파일러(컴퓨터)는 알아봄... 사람이 못알아봄.
int sumNumbers(int A, int B);			// 위 랑 똑같음..친절할뿐..
//int sumNumbers(int height, int speed);  // 사람이 알아봄.  친절한 함수 선언.!!

// 메인
int main()
{
	int num1 = 0;
	int num2 = 0;

	// 입력
	printf("\n A : ");
	scanf_s("%d", &num1);
	printf("\n B : ");
	scanf_s("%d", &num2);

	//// 출력
	//printf("\n\n A와 B의 합 : %d\n\n", sumNumbers(num1, num2));   // 80% 짜리...

	// 함수 호출
	int result = sumNumbers(num1, num2);

	// 출력
	printf("\n\n A와 B의 합 : %d\n\n", result);

	return 0;
}

int sumNumbers(int A, int B)
{
	//int sum = 0;
	//sum = A + B;
	//return sum;

	return A + B;
}
*/

/*
//=========================================================
// 전역 변수 & 지역 변수

// 전역 (global) / 지역 (local)

//지역 변수 : 한 지역에서만 사용할 수 있는 변수.

//() {}[]

//지역 ->  { }  중괄호에 의해 만들어지는 영역.



#include <stdio.h>

int funtionTest()
{
	int temp = 5;
	temp += result;   // 당연히 에러..

	return temp;
}

int main()
{
	int result = 10;
	printf("result 결과 : %d \n", funtionTest());

	return 0;
}
*/
/*
#include <stdio.h>

int global = 10;

int HP = 100;
int gold = 1000;
int cash = 10000;

int globalFuntionTest()
{
	global += 5;
	printf("함수에서 전역 변수 : %d\n", global);	

	return 0;
}

int main()
{
	int result = 10;

	printf("전역 변수 : %d \n", global);

	global += 100;   // 이런식은 애로사항!! 원치않는 값 변경..
	globalFuntionTest();	

	printf("전역 변수 : %d \n", global);

	return 0;
}
*/