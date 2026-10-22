
/*
// 동적 메모리 할당!!  (C언어)

// malloc & free

#include <stdio.h>
#include <stdlib.h>

int main()
{
	int student = 0;		// 학생수 (입력)
	int i, input;

	int* score;				//	학생즐의 수학점수
	int Sum = 0;			//	총점

	printf("학생수는? : ");
	scanf_s("%d", &student);

	// 메모리 할당.
	score = (int*)malloc(student * sizeof(int));

	// 점수 입력
	for (i = 0; i < student; i++)
	{
		printf("학생 %d 번의 수학 점수 : ", i + 1);
		scanf_s("%d", &input);

		score[i] = input;
	}

	// 총점
	for (i = 0; i < student; i++)
	{
		Sum += score[i];
	}

	// 출력
	printf("전체 학생 평균 수학 점수 : %d", Sum / student);

	// 메모리 반환!!!
	free(score);

	return 0;
}
*/

/*
//==============================================================
// C++ 객체 지향!!  객체의 사이즈를 자동(?) 할당

// 객체지향프로그래밍!!  생성과 삭제가 빈번하게 일어남!!  -> 생성삭제를 편하게 하자!!

// new & delete

//#include <stdio.h>
//#include <stdlib.h>
#include <iostream>

using namespace std;

int main()
{
	int student = 0;		// 학생수 (입력)
	int i, input;

	int* score;				//	학생즐의 수학점수
	int Sum = 0;			//	총점

	//printf("학생수는? : ");
	//scanf_s("%d", &student);
	cout << "학생수는? : ";
	cin >> student;


	// 메모리 할당.
	//score = (int*)malloc(student * sizeof(int));   // score[student];
	score = new int[student];

	// 점수 입력
	for (i = 0; i < student; i++)
	{
		//printf("학생 %d 번의 수학 점수 : ", i + 1);
		//scanf_s("%d", &input);
		//score[i] = input;

		cout << "학생 " << i + 1 << " 번의 수학 점수 : ";
		cin >> score[i];
	}

	// 총점
	for (i = 0; i < student; i++)
	{
		Sum += score[i];
	}

	// 출력
	//printf("전체 학생 평균 수학 점수 : %d", Sum / student);
	cout << "전체 학생 평균 수학 점수 : " << Sum / student << endl;

	// 메모리 반환!!! 중요!!중요!!중요!!중요!!중요!!중요!!중요!!
	//free(score);
	delete[] score;

	return 0;
}
*/