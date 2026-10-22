
// 메모리의 동적 할당. ( Dynamic Allocation )
/*
#include <stdio.h>
#include <stdlib.h>

//	// 직접 힙 영역에 메모리를 할당할 수 있게 해준다.
//	malloc();
//	함수원형 : void* malloc(size_t size);
//	
//	// 할당받은 메모리 공간을 운영체체로 되돌려 준다.
//	free();
//	함수 원형 : void free(void* memblock);
//	
//	// 직접 힙 영역에 메모리를 할당할 수 있게 해준다.메모리 크기를 두개로 나누어 받는다.
//	calloc();
//	함수 원형 : void* calloc(rsize_t number, size_t size);
//	
//	// 할당된 메모리의 크기를 바꾸어 재할당 할떄 사용.
//	realloc();
//	함수 원형 : void* realloc(void* memblock, rsize_t size);


int main()
{
	//int arr2[100] = {};

	int SizeOfArray = 0;
	int* arr;

	printf("만들고 싶은 배열의 수 : ");
	scanf_s("%d", &SizeOfArray);

	arr = (int*)malloc(sizeof(int) * SizeOfArray);
	// int arr[SizeOfArray] 와 동일한 작업을 한 크기의 배열을 생성!! -> 프로그램이 종료후에도 자동 삭제 안됨!!!

	free(arr);   // 해제!!  ( 생성보다 더 중요!!! 마니마니!! )

	return 0;
}

*/
//-----------------------------------------------
/*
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