/*
// 구조체 (Struct)

struct 구조체이름
{
	멤버변수1의타입 멤버변수1이름;
	멤버변수2의타입 멤버변수2이름;
};

struct MyStruct
{
	float HP;
	int Att;
	int Def;
	int Dex;		
};


typedef struct 구조체이름 구조체의새로운이름;


typedef struct MyStruct
{
	float HP;
	int Att;
	int Def;
	int Dex;
} MyStruct2;


// 구조체의 멤버에 접근
MyStruct2.HP;

*/

/*
#include <stdio.h>

int main()
{
	char book_title[31];
	char book_author[31];
	int book_price[31];

	char book_title[10][30];
	char book_author[10][30];
	int book_price[10];


	return 0;
}
*/

/*
#include <stdio.h>

struct book
{
	char title[30];
	char author[30];
	int price;
};


int main()
{
	struct book my_book = { "C++", "teacher", 36000 };
	struct book java_book = { "Java", "tea", 20000 };

	printf(" %s, %s, %d \n", my_book.title, my_book.author, my_book.price);

	printf(" %s, %s, %d \n", java_book.title, java_book.author, java_book.price);

	return 0;
}
*/

/*
// 구조체의 배열 선언
#include <stdio.h>

struct book
{
	char title[30];
	char author[30];
	int price;
};

int main()
{
	book TextBook[] =
	{
		{ "C++", "teacher", 36000 },
		{ "Java", "tea", 20000 },
		{ "C", "teacher", 100 },
		{ "++", "teaer", 20 },
		{ "+", "tcher", 136000 }
	};

	//TextBook[0].title = "C++";

	for (int i = 0; i < 5; i++)
	{
		printf(" %s, %s, %d \n", TextBook[i].title, TextBook[i].author, TextBook[i].price);
	}

	return 0;
}
*/

/*
//------------------------------------
// 구조체를 가리키는 포인터

struct 구조체이름* 구조체포인터이름;


#include <stdio.h>

struct book
{
	char title[30];
	char author[30];
	int price;
};

int main()
{
	book SBook = { "C++", "teacher", 36000 };
	book* pBook;	// 구조체 포인터

	pBook = &SBook;

	printf("%s\n", SBook.title);
	
	printf("%s\n", (*pBook).title);

	//-----------------------------------------
	printf(" %s, %s, %d \n", SBook.title, SBook.author, SBook.price);


	printf(" %s, %s, %d \n", (*pBook).title, (*pBook).author, (*pBook).price);

	printf(" %s, %s, %d \n", pBook->title, pBook->author, pBook->price);

	return 0;
}
*/

/*
// 공용체(union)

#include <stdio.h>

typedef union 
{
	unsigned char a;
	unsigned short b;
	unsigned int c;
}SHAREDATA;

int main()
{
	SHAREDATA var;
	var.c = 0x12345678;

	printf("%x\n", var.a);
	printf("%x\n", var.b);
	printf("%x\n", var.c);

	return 0;
}
// 결과.
78
5678
12345678
*/

/*
// 열거체(enumerated Types)

// 새로운 타입을 선언하면서, 정수 형으로 같이 명시한다.

#include <stdio.h>

//enum Weather 
//{
//	SUNNY,	// 0
//	CLOUD,	// 1
//	RAIN,	// 2
//	SNOW	// 3
//};
//
//enum Weather
//{
//	SUNNY = 7,	// 7
//	CLOUD,		// 8
//	RAIN,		// 9
//	SNOW		// 10
//};

enum Weather
{
	SUNNY = 7,	// 7
	CLOUD = 10,	// 10
	RAIN  = 20,	// 20
	SNOW  = 30	// 30
};

int main()
{
	enum Weather wt;

	wt = SUNNY;

	switch (wt)
	{
		case SUNNY:
			puts("맑음");
			break;
		case CLOUD:
			puts("흐림");
			break;
		case RAIN:
			puts("비");
			break;
		case SNOW:
			puts("눈");
			break;
		default:
			break;
	}

	printf(" %d %d %d %d\n", SUNNY, CLOUD, RAIN, SNOW);

	return 0;
}

// 결과
맑음
7 10 20 30

*/