#include <stdio.h>		//	기본
#include <stdlib.h>		//	랜덤
#include <time.h>		//	시간
#include <Windows.h>	//	콘솔 조작을 위한 헤더 파일

// 글자색을 바꾸는 Windows 함수(test)
void setColor(unsigned short text, unsigned short back)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text | (back << 4));
}


int main(){
	// 로또 프로그램

	// 미리 사용 변수 정의.
	int lotto[6] = { 1,2,3,4,5,6 };  //	6자리 숫자. (배열)
	int seed = 0;					 //	랜덤값(입력받을 변수 : 행운의 씨앗! = 랜덤값을 조금이라도 보정하기 위한 수단)
	int i = 0, j = 0;				 //	반복자
	int temp = 0;					 //	임시
	int cnt = 0;					 //	중복 세기를 위한 변수.

	//	1.인터페이스(소소한)
	system("title 로또 번호 생성기");		
	system("mode con:cols=52 lines=40");	//	윈도우(운영체제)에 따라 다름.

	// (test #1) 글자색 알아보기. (16개)

		// 0 ~ 15 : 글자색
		// 16진수 : 0 1 2 3 4 5 6 7 8 9 A B C D E F

		// 0 = 검은색      8 = 회색
		// 1 = 파란색      9 = 연한 파란색
		// 2 = 녹색        A = 연한 녹색
		// 3 = 청록색      B = 연한 청록색
		// 4 = 빨간색      C = 연한 빨간색
		// 5 = 자주색      D = 연한 자주색
		// 6 = 노란색      E = 연한 노란색
		// 7 = 흰색        F = 밝은 흰색

	//for (i = 0; i < 16; i++)
	//{
	//	setColor(i, 0);
	//	printf("   SetColor %d \n", i);
	//}

	// (test #1) 글자색 알아보기. (16개)
	system("color e");		//	첫자리 : 글자색!!
	system("color e4");		//	첫자리 : 배경색!!		두번째 : 글자색!!

	//	2.화면에 제목 출력
	printf("\t***** 로또 번호 생성기 *****\n\n");

	//	3.입력부분(랜덤수를 확보하기 위한!!)
	while(true)
	{
		// 1 ~ 7 사이의 숫자를 정상적으로 입력할때까지 반복!!
		printf("행운의 숫자를 입력해 주세요 (1~7) : ");
		scanf_s("%d", &seed);

		if (seed > 7 || seed < 1)
		{
			printf("범위 내 숫자를 입력해 주세요.\n");
			continue;
		}
		break;
	}

	//	4. 랜덤 초기화에 적용 (Seed값 적용)
	srand(seed * (unsigned int)time(NULL));

	//	5. 연출 화면 (기대감을 높이기 위한 딜레이)
	for (i = 0; i < 5; i++)
	{
		system("cls");
		system("color 0a");
		printf("\t***** 로또 번호 생성기 *****\n\n");
		printf("   ☆★☆★☆★ 번호 생성중.   ☆★☆★☆★");
		Sleep(200);

		system("cls");
		system("color 1b");
		printf("\t***** 로또 번호 생성기 *****\n\n");
		printf("   ★☆★☆★☆ 번호 생성중..  ★☆★☆★☆");
		Sleep(200);

		system("cls");
		system("color 2c");
		printf("\t***** 로또 번호 생성기 *****\n\n");
		printf("   ★☆★☆★☆ 번호 생성중... ★☆★☆★☆");
		Sleep(200);

		system("cls");
		system("color 3d");
		printf("\t***** 로또 번호 생성기 *****\n\n");
		printf("   ★☆★☆★☆ 번호 생성중.... ★☆★☆★☆");
		Sleep(200);

		system("cls");
		system("color 4e");
		printf("\t***** 로또 번호 생성기 *****\n\n");
		printf("   ★☆★☆★☆ 번호 생성중.....★☆★☆★☆");
		Sleep(200);
	}

	system("cls");
	system("color 0e");

	//	6. 숫자 추려내기 (중복이 없도록)
	while (cnt != 7)					//	숫자 중복의 횟수가 7이 아닐 경우까지 반복!!
	{
		cnt = 0;						//	중복 숫자 초기화.

		for (i = 0; i < 6; i++)
		{
			// 랜덤 범위는 1 ~ 45 까지...
			temp = rand() % 45 + 1;

			// 현재 번호를 저장.
			lotto[i] = temp;

			// 이전에 생성된 번호와 같은지 비교.
			for(j = 0; j < i; j++)
			{
				// 중복된게 있다면, 중복되지 않도록 다시 생성.
				if (lotto[j] == temp)
				{
					i--;
					// 중복 횟수를 증가..
					cnt++;
				}
			}
		}
		// 번호 6개가 생성되었을때 중복의 횟수가 7회면 종료!!!
	}

	//	7. 숫자를 오름차순으로 정렬.
	for (i = 0; i < 5; i++)
	{
		for (j = i + 1; j < 6; j++)
		{
			if (lotto[i] > lotto[j])
			{
				temp = lotto[i];
				lotto[i] = lotto[j];
				lotto[j] = temp;
			}
		}
	}

	//	8. 최종 출력
	printf("\t***** 로또 번호 생성기 *****\n\n");
	printf("\a 생성된 행운의 번호 : ");				// \a 시스템 비프음 발생

	for (i = 0; i < 6; i++)
	{
		printf("\a%d ", lotto[i]);
		Sleep(1000);
	}

	//	9. 종료 (대기포함)
	printf("\n\n    프로그램을 종료 합니다. \n\n\n");
	Sleep(2000);		//	2초 딜레이
	system("pause");	//	일시 정지.. 

	return 0;		 
}