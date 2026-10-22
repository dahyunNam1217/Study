
// 게임

// 1. 조작
// 2. 경쟁
// 3. 결과 (승/패)


// 비디오 게임  = 컴퓨터 게임

// 4. 판정, 기술 (컴퓨터)


//-----------------------------------------------

// 주사위 게임!!  (컴퓨터 게임)

// 플레이어 vs 컴퓨터 (1인용)

/*
1. 주사위를 번갈아 던지고 (2번)
2. 전체 세번째 던진 주사위 눈의 값이 더 큰 플레이어가 이기는 게임

- 프로그램 실행 -> 바로 게임을 실행.

* 게임 설명 : printf 를 통해서 소개와 가이드.
* 게임 진행 : scanf를 통해서 사용자의 입력을 유도.
			1 번을 누르면 주사위를 굴리고
			2 번을 누르면 현재 점수, 게임 상황을 보여준다.

* 플레이어나 컴퓨터가 주사위를 굴릴때마다 각각의 변수에 값을 더하거나 저장.
* 주사위를 3번 굴려 게임이 끝나면
* 게임 결과를 보여주고, 승패를 결정 짓는다.

//-----------------------------------------------
*/

/*
#include <stdio.h>
#include <stdlib.h>			//	srand(); rand();
#include <time.h>			//	time();

int main()
{
	time_t t;	
	
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");
	t = time(NULL);	printf("%lld\n", t); system("pause");   // 1744014481
	
	system("cls"); system("pause");

	return 0;
}
*/

/*
// 주사위 랜덤
#include <stdio.h>
#include <stdlib.h>			//	srand(); rand();
#include <time.h>			//	time();

int main()
{
	srand(time(NULL));     // 난수 초기화.

	int cnt = 0;

	while (cnt < 10)
	{
		int random = rand() % 6 + 1;   // 1 ~ 6 까지의 값을 저장.

		printf("%d\n", random);

		cnt++;
	}

	return 0;
}
*/

//--------------------------------------------------
/*
#include <stdio.h>
#include <stdlib.h>			//	srand(); rand();
#include <time.h>			//	time();
#include <Windows.h>		//	sleep();

void gameInfo();			// 1. 게임 설명
void playInfo();			// 2. 플레이 선택 화면
void checkScore(int, int);	// 3. 현재 점수 확인
void showEnding(int, int);	// 4. 게임 종료 및 엔딩

int main()
{
	// 게임 데이터(변수) 선언
	int diceCount = 0;		// 현재 몇번이나 주사위를 굴렸는지 확인하는 변수.
	int diceEnd = 3;		// 총 주사위를 몇번 굴릴지 결정하는 변수. 3번
	int mScore = 0;			// 플레이어의 점수
	int CScore = 0;			// 컴퓨터의 점수
	int selection = 0;		// 플레이어가 게임 진행중 몇번을 선택했는지 입력받는 변수.

	// 랜덤 초기화
	srand(time(NULL));

	// 게임 소개? 설명?
	gameInfo();

	// 게임 반복
	while( diceCount < diceEnd)
	{
		// 플레이 설명.
		playInfo();

		// 입력 (1,2 번)
		scanf_s("%d", &selection);


		// 메뉴

		// 주사위 굴리기...
		if(selection == 1)
		{
			// 주사위 값을 가져오기.
			int mResult = (rand() % 6) + 1;
			int cResult = (rand() % 6) + 1;

			// 주사위 눈의 합 저장.
			mScore += mResult;
			CScore += cResult;

			// 게임 플레이 연출..... & 게임 정보.
			printf("\n 플레이어의 차례입니다. 주사위를 굴립니다. \n");
			printf(" 주사위의 눈은 %d 입니다.\n", mResult);
			printf(" 현재 총 점수는 %d 입니다.\n", mScore);

			printf("\n 컴퓨터의 차례입니다. 주사위를 굴립니다. \n");
			printf(" 주사위의 눈은 %d 입니다.\n", cResult);
			printf(" 현재 총 점수는 %d 입니다.\n", CScore);

			// 진행 턴 증가 & 저장.
			diceCount++;
		}
		// 현재 점수 확인
		else if(selection == 2)
		{
			checkScore(mScore, CScore);
		}
		// 그외 상황
		else
		{
			printf("잘못 입력 하셨습니다.\n");
			system("pause");
			system("cls");
		}
	}

	// 결과 출력
	// showEnding(1, 1);		// QA 코드(test)
	showEnding(mScore, CScore);

	return 0;
}

void gameInfo()
{
	printf("===============================================================\n");
	printf("| 게임 설명 :                                                 |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 주사위를 총 3번 굴려                                        |\n");
	printf("| 전체 주사위 눈의 합이 더 높은 쪽이 이기게 됩니다.           |\n");
	printf("|                                                             |\n");
	printf("| 주사위 게임을 시작하겠습니다.                               |\n");
	printf("===============================================================\n");
}

void playInfo()
{
	printf("===============================================================\n");
	printf("| 주사위를 굴려주세요 :                                       |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 1번 : 주사위 굴리기                                         |\n");
	printf("| 2번 : 현재 주사위 눈의 합 확인하기                          |\n");
	printf("===============================================================\n");
}

void checkScore(int _mScore, int _CScore)
{
	system("cls");
	printf("===============================================================\n");
	printf("| 현재 각 플레이어의 점수 입니다.                             |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 플레이어의 점수 : %2d                                        |\n", _mScore);
	printf("| 컴퓨터의 점수   : %2d                                        |\n", _CScore);
	printf("===============================================================\n");
}

void showEnding(int _mScore, int _CScore)
{
	printf("===============================================================\n");
	printf("|                       << 최종 점수 >>                       |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 플레이어의 점수 : %2d                                        |\n", _mScore);
	printf("|                                                             |\n");
	printf("| 컴퓨터의 점수   : %2d                                        |\n", _CScore);
	printf("|                                                             |\n");
	printf("===============================================================\n");

	// 승패 알림
	if (_mScore > _CScore)
	{
		printf("|          ★☆★     플레이어의 승리       ★☆★            |\n");
		printf("===============================================================\n");
	}
	else if (_mScore < _CScore)
	{
		printf("|          ★☆★     컴퓨터의 승리       ★☆★              |\n");
		printf("===============================================================\n");
	}
	else
	{
		printf("|          ★☆★         무승부          ★☆★              |\n");
		printf("===============================================================\n");
	}
}
*/

//----------------------------------------------------------------------------------
// 게임의 재미 요소!! 킥 추가..버전..


//--------------------------------------------------

#include <stdio.h>
#include <stdlib.h>			//	srand(); rand();
#include <time.h>			//	time();
#include <Windows.h>		//	sleep();

void gameInfo();			// 1. 게임 설명
void playInfo();			// 2. 플레이 선택 화면
void checkScore(int, int);	// 3. 현재 점수 확인
void showEnding(int, int);	// 4. 게임 종료 및 엔딩

int main()
{
	// 게임 데이터(변수) 선언
	int diceCount = 0;		// 현재 몇번이나 주사위를 굴렸는지 확인하는 변수.
	int diceEnd = 3;		// 총 주사위를 몇번 굴릴지 결정하는 변수. 3번
	int mScore = 0;			// 플레이어의 점수
	int CScore = 0;			// 컴퓨터의 점수
	int selection = 0;		// 플레이어가 게임 진행중 몇번을 선택했는지 입력받는 변수.

	// 랜덤 초기화
	srand(time(NULL));

	// 게임 소개? 설명?
	gameInfo();

	// 게임 반복
	while (diceCount < diceEnd)
	{
		// 플레이 설명.
		playInfo();

		// 입력 (1,2 번)
		scanf_s("%d", &selection);


		// 메뉴

		// 주사위 굴리기...
		if (selection == 1)
		{
			// 주사위 값을 가져오기.
			int mResult = (rand() % 6) + 1;
			int cResult = (rand() % 6) + 1;

			// 주사위 눈의 합 저장.
			mScore += mResult;
			CScore += cResult;

			// 게임 플레이 연출 추가!!!..... & 게임 정보.
			printf("\n 플레이어의 차례입니다. 주사위를 굴립니다. \n");

			//Sleep(500);   // 1/1000 초
			Sleep(500); 			printf("\n\n 떼");
			Sleep(500); 			printf(".구");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf("\n\n");

			printf(" 주사위의 눈은 %d 입니다.\n", mResult);
			printf(" 현재 총 점수는 %d 입니다.\n", mScore);

			Sleep(1000);

			printf("\n 컴퓨터의 차례입니다. 주사위를 굴립니다. \n");

			Sleep(500); 			printf("\n\n 떼");
			Sleep(500); 			printf(".구");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".루");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf(".");
			Sleep(500); 			printf("\n\n");

			printf(" 주사위의 눈은 %d 입니다.\n", cResult);
			printf(" 현재 총 점수는 %d 입니다.\n", CScore);

			// 진행 턴 증가 & 저장.
			diceCount++;

			system("pause");
			system("cls");
		}
		// 현재 점수 확인
		else if (selection == 2)
		{
			checkScore(mScore, CScore);
		}
		// 그외 상황
		else
		{
			printf("잘못 입력 하셨습니다.\n");
			system("pause");
			system("cls");
		}
	}

	// 결과 출력
	// showEnding(1, 1);		// QA 코드(test)
	showEnding(mScore, CScore);

	return 0;
}

void gameInfo()
{
	printf("===============================================================\n");
	printf("| 게임 설명 :                                                 |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 주사위를 총 3번 굴려                                        |\n");
	printf("| 전체 주사위 눈의 합이 더 높은 쪽이 이기게 됩니다.           |\n");
	printf("|                                                             |\n");
	printf("| 주사위 게임을 시작하겠습니다.                               |\n");
	printf("===============================================================\n");
}

void playInfo()
{
	printf("===============================================================\n");
	printf("| 주사위를 굴려주세요 :                                       |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 1번 : 주사위 굴리기                                         |\n");
	printf("| 2번 : 현재 주사위 눈의 합 확인하기                          |\n");
	printf("===============================================================\n");
}

void checkScore(int _mScore, int _CScore)
{
	system("cls");
	printf("===============================================================\n");
	printf("| 현재 각 플레이어의 점수 입니다.                             |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 플레이어의 점수 : %2d                                        |\n", _mScore);
	printf("| 컴퓨터의 점수   : %2d                                        |\n", _CScore);
	printf("===============================================================\n");
}

void showEnding(int _mScore, int _CScore)
{
	printf("===============================================================\n");
	printf("|                       << 최종 점수 >>                       |\n");
	printf("---------------------------------------------------------------\n");
	printf("| 플레이어의 점수 : %2d                                        |\n", _mScore);
	printf("|                                                             |\n");
	printf("| 컴퓨터의 점수   : %2d                                        |\n", _CScore);
	printf("|                                                             |\n");
	printf("===============================================================\n");

	// 승패 알림
	if (_mScore > _CScore)
	{
		printf("|          ★☆★     플레이어의 승리       ★☆★            |\n");
		printf("===============================================================\n");
	}
	else if (_mScore < _CScore)
	{
		printf("|          ★☆★     컴퓨터의 승리       ★☆★              |\n");
		printf("===============================================================\n");
	}
	else
	{
		printf("|          ★☆★         무승부          ★☆★              |\n");
		printf("===============================================================\n");
	}
}
