
// 공룡 게임..     (시간, 키 입력?, 딜레이)

#include <stdio.h>
#include <time.h>			//	time();
#include <conio.h>			//	콘솔의 커서 위치 조작.
#include <Windows.h>		//	Sleep();

#define DINO_BOTTOM_Y	12	// 초기값
#define TREE_BOTTOM_Y	20
#define TREE_BOTTOM_X	45

// 0. 게임 스타트 화면(씬) : 게임 설명, 일시정지 기능.
void StartGameInfo();

// 1. 게임 플레이..   GameMain();  -> main()


// 2. 게임 오버(씬)..   점수 표시 화면.
void DrawGameOver(int score);

// [게임 시스템] 게임 함수.
void SetConsoleView();						// 화면 조정.
void GotoXY(int x, int y);					// 콘솔 좌표 이동.(커서 이동)
bool isCollision(int treeX, int dinoY);		// 충돌 처리 함수.
int GetKeyDown();							// 키보드 값을 처리.

// [게임 그래픽] 게임 함수.
void DrawDino(int dinoY);					// 공룡을 그리는 함수
void DrawTree(int treeX);					// 나무를 그리는 함수

int main()
{
	// 콘솔 화면 수정(사이즈 조정) Setting
	SetConsoleView();

	// 게임 로고 & 시작 대기 화면.
	StartGameInfo();

	// 게임 데이터..(플레이)
	bool isJumping = false;		//	캐릭터 상태(플래그)
	bool isBottom = false;
	int gravity = 3;
	//bool legFlag = true;		// 지역 변수로 사용.

	int dinoY = DINO_BOTTOM_Y;	//	= 12
	int treeX = TREE_BOTTOM_X;	//	= 45

	// 게임 데이터..(스코어)
	int score = 0;				//	게임 점수 (1초당 생존 +1점수)
	clock_t start, curr;		//	변수 초기화.
	start = clock();			//	시작 시간 초기화.

	// 게임 반복 처리.
	while (true)
	{
		// 게임 오버 판정. (충돌 되었는지 체크!!)
		if (isCollision(treeX, dinoY))
		{
			break;		//	충돌이 감지되면 while 루프 중지.
		}

		//-----------------------
		// 점프 부분 (데이터 처리)
		// 조작 : z키가 눌렸고, 공룡 상태 바닥인 경우
		if (GetKeyDown() == 'z' && isBottom)
		{
			isJumping = true;
			isBottom = false;
		}

		//-----------------------
		// 점프 부분 (위치 처리)

		// 점프 중이라면 y를 감소.. 점프가 끝났다면 y를 증가.
		if (isJumping)
		{
			dinoY -= gravity;		//	상승
		}
		else
		{
			dinoY += gravity;		//	하강
		}

		// y가 계속해서 증가하는것을(하강)을 막기 위해 바닥을 지정.
		if (dinoY >= DINO_BOTTOM_Y)
		{
			dinoY = DINO_BOTTOM_Y;
			isBottom = true;		//	바닥에 공룡이 존재하는 경우, ioBottom 플래그를 true 처리!! (state 처리부분)
		}

		// 점프의 맨 위를 찍으면 (Apex) 점프가 끝난 상황..
		if (dinoY <= 3)
		{
			isJumping = false;
		}

		//-----------------------
		// 나무 부분 (위치 처리)
		treeX -= 2;
		if (treeX <= 0)
		{
			treeX = TREE_BOTTOM_X;		//	= 45
		}

		//================================= 렌더링 부분.

		// 공룡 그리기
		DrawDino(dinoY);

		// 나무 그리기
		DrawTree(treeX);

		// 점수 처리
		curr = clock();

		//// 개발용 출력(점수& 위치& 수치)
		//GotoXY(0, 2);
		//printf("시간: %d, 스코어: %d", curr, score);

		// 점수 증가 (1초마다 점수 증가)
		if ((curr - start) / CLOCKS_PER_SEC >= 1)		// 1초가 되었음.
		{
			score++;			// 1초마다 스코어 UP +1
			start = clock();	// 시작시간 초기화..
		}

		// 화면 갱신..(refresh)
		//Sleep(500);					//	테스트를 위해... 느리게...
		Sleep(100);
		system("cls");

		// UI 출력
		GotoXY(22, 1);					//	커서를 화면 한가운데 위쪽에 배치 출력한다.
		printf("Score: %d", score);		//	점수 출력.
	}

	// 게임오버 메뉴 호출.
	DrawGameOver(score);

	// 일시정지.
	system("pause");

	return 0;
}

// 게임 시작 화면.
void StartGameInfo()
{
	system("cls");
	int x = 17;
	int y = 7;
	GotoXY(x, y);		printf("==============================");	//	30개
	GotoXY(x, y + 1); 	printf("====== D I N O  G A M E ======");
	GotoXY(x, y + 2);	printf("==============================");

	GotoXY(x, y + 5);	printf("PRESS ANY KEY : JUMP KEY = z");

	GotoXY(x - 1, y + 10);	system("pause");

	system("cls");
}

void DrawGameOver(int score)
{
	system("cls");
	int x = 17;
	int y = 7;
	GotoXY(x, y);		printf("==============================");	//	30개
	GotoXY(x, y + 1); 	printf("====== G A M E  O V E R ======");
	GotoXY(x, y + 2);	printf("==============================");

	GotoXY(x, y + 5);	printf(" SCORE : %d", score);

	GotoXY(x - 1, y + 10);	system("pause");

	system("cls");
}

// 화면 조정
void SetConsoleView()
{
	system("cls");
	system("mode con:cols=100 lines=25");	//	윈도우(운영체제)에 따라 다름.
	system("title DINOGAME");
}

// 커서의 위치를 이동하는 함수.
void GotoXY(int x, int y)
{
	COORD Pos;
	Pos.X = x * 2;
	Pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

// 충돌을 처리하는 함수, 충돌 했으면 True, 아니면 False 를 리턴.
bool isCollision(int treeX, int dinoY)
{
	// 나무의 X가 공룡의 몸쪽에 있는 경우
	// 공룡의 Y 높이가 충분치 않다면.. ==>  충돌로 처리.

	//// 개발용 출력...
	//GotoXY(0, 0);
	//printf("treeX: %d, dinoY: %d", treeX, dinoY);

	// 충돌이 되면 True를 리턴
	if(treeX <= 8 && treeX >= 4 && dinoY > 8)
	{
		//// 개발용 출력...
		//GotoXY(0, 1);		
		//printf("충돌!!");

		return true;
	}

	return false;
}

// 조작 함수.(키보드 값을 처리)
int GetKeyDown()
{
	if (_kbhit() != 0)
	{
		int temp = _getch();
		return temp;
	}
	return 0;
}

void DrawDino(int dinoY)
{
	GotoXY(0, dinoY);				//	상하 이동만 처리.
	static bool legFlag = true;		//	함수 내부에서만 사용하는 경우. 편의성을 위해서 사용.

	//printf("□□□□□□□□□□□□□□□□□□"); // 18개
	//printf("$$$$$$$$$$$$$$$$$$");

	printf("         $$$$$$$  \n");
	printf("        $$$ $$$$$ \n");
	printf("        $$$$$$$$$$\n");
	printf("$       $$$       \n");
	printf("$$      $$$$$$$$  \n");
	printf("$$$    $$$$$$     \n");
	printf(" $$$$$$$$$$$$$$$$ \n");
	printf("  $$$$$$$$$$$$$   \n");
	printf("   $$$$$$$        \n");
	printf("    $$$$$$$       \n");

	if (legFlag)
	{
		printf("    $$    $$$      \n");
		printf("    $$$            \n");
		legFlag = false;
	}
	else
	{
		printf("    $$$   $$       \n");
		printf("          $$$      \n");
		legFlag = true;
	}

	// legFlag = !legFlag;		//	자동 반전..
}

void DrawTree(int treeX)
{
	GotoXY(treeX, TREE_BOTTOM_Y	   );	printf("####");
	GotoXY(treeX, TREE_BOTTOM_Y + 1);	printf("####");
	GotoXY(treeX, TREE_BOTTOM_Y + 2);	printf(" || ");
	GotoXY(treeX, TREE_BOTTOM_Y + 3);	printf(" || ");
	GotoXY(treeX, TREE_BOTTOM_Y + 4);	printf(" || ");
}
