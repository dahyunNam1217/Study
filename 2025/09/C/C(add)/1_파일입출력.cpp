
// 문서에 데이터 저장하기.


// 파일의 종류

// 1. 바이너리 파일. (binary file)     // 01010111 2진수 / 16진수
// 2. 텍스트 파일.   (text file)		  // 사람이 알아볼 수 있는 문자열로 이루어진 파일.

// a.txt = 텍스트 파일에 문자 내용을 기록한다.

// 파일 입출력.

// fopen, fputs,  fget,  fgetchar, fclose

// C 언어에서 스트림(Stream)은 바이트들이 순서대로 입출력 되는 논리적인 장치.

// 함수 원형 : FILE* fopen(char const * _Filename, char const* _Mode);

// r = read  / 읽기 모드
// w = write / 쓰기 모드
// t = text 모드
// b = 바이너리 모드 (2진 모드)
// a = 추가 모드
// + = 읽기/쓰기 모드로 'r','w','a' 와 함께 사용.

/*
//--------------------------------------------
// 텍스트 파일.

#include <stdio.h>

int main()
{
	FILE* fp;

	//fp = fopen("a.txt", "w");		//	오픈..
	fp = fopen("a.txt", "wt");		//	오픈.. & 쓰기 & 텍스트 모드.

	if (fp == NULL)
	{
		printf("Write Error!!\n");
		return 0;
	}

	fputs("Hello world!!! \n", fp);

	fclose(fp);						//	닫기!! 무조건 닫아야함!!!

	return 0;
}
*/

/*
//--------------------------------------------
// 바이너리 파일. (binary file)
#include <stdio.h>

int main()
{
	char buffer[20] = {};
	char temp[20] = "File I/O binary";

	// save
	FILE* handleWrite = fopen("test.dat", "wb");
	fwrite(temp, 1, 15, handleWrite);
	fclose(handleWrite);

	// load
	FILE* handleRead = fopen("test.dat", "rb");
	fread(buffer, 1, 15, handleRead);
	printf("%s", buffer);
	fclose(handleRead);

	return 0;
}

// 함수 설명 (파일 입출력 함수) -함수원형
int fputc(int c, FILE* stream);
int fputs(const char* string, FILE* stream);
char* fgets(char* string, int n, FILE* stream);
int fprintf(FILE* stream, const char* string, ...);
int fscanf(FILE* stream, const char* string, ...);;
int fclose(FILE* stream);
*/


/*
// 파일 위치 지정자..

// a.txt = "Hello world!!!"

#include <stdio.h>

int main()
{
	FILE* fp = fopen("a.txt", "r");
	fgetc(fp);
	fgetc(fp);
	fgetc(fp);
	fgetc(fp);
	// "Hello world!!!" 의 o를 가리킴.  (파일의 지정자)
	printf("%c \n", fgetc(fp));	

	fseek(fp, 0, SEEK_SET);		//	파일의 지정자를 맨 앞으로...

		// SEEK_CUR	파일 포인터의 현재 위치
		// SEEK_END	파일 끝
		// SEEK_SET	파일 시작

	printf("%c \n", fgetc(fp));		// H를 출력함.

	fclose(fp);

	return 0;
}
*/

/*
//------------------------------------------------------------------------
// 파일을 입력 받아서 (영어) 소문자를 대문자로, 대문자를 소문자로 변환하기.

// 힌트 : 아스키코드를 사용.


#include <stdio.h>

int main()
{
	//  파일 오픈
	FILE* fp = fopen("aAbBcC.txt", "r+");
	char c;

	//  파일 체크
	if (fp == NULL)
	{
		printf("파일열기 실패!!\n");
		return 0;
	}

	// 파일을 끝까지 읽기
	while ((c = fgetc(fp)) != EOF)	// 파일의 끝까지 읽기
	{
		// 대문자인 경우 (60 ~ 90) 
		if (c >= 65 && c <= 90)
		{
			// 한칸 앞으로 이동
			fseek(fp, -1, SEEK_CUR);

			// 소문자로 바뀐값을 저장.
			fputc(c + 32, fp);

			// 원래 위치로 복귀.
			fseek(fp, 0, SEEK_CUR);
		}
		// 소문자인 경우 (97 ~ 122)
		else if (c >= 97 && c <= 122)
		{
			// 한칸 앞으로 이동
			fseek(fp, -1, SEEK_CUR);

			// 대문자로 바뀐값을 저장.
			fputc(c - 32, fp);

			// 원래 위치로 복귀.
			fseek(fp, 0, SEEK_CUR);
		}
	}

	// 파일 닫기.
	fclose(fp);      // 중요!!

	return 0;
}
*/