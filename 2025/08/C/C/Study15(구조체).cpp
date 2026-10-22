
// 구조체 = 하나 이상의 변수를 묶어서 좀 더 편리하게 사용할수 있도록 도와주는 도구.

/*
struct MyStruct
{

};

선언 형식 : [구조체 선언] [구조체 이름] { 구조체 멤버들 };
*/

// 학생 관리 프로그램..

// 학생 이름
// 학번
// 나이
// 전화번호
/*
#include <stdio.h>

int main()
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000

	//-------------------------------------

	char name_01[15];			//	아이유
	int id_01;
	int age_01;
	char phoneNumber_01[14];	// 000-0000-0000

	char name_02[15];			//	안유진
	int id_02;
	int age_02;
	char phoneNumber_02[14];	// 000-0000-0000

	//=====================================

	char name[3][15];			//	차은우
	int id[3];
	int age[3];
	char phoneNumber[3][14];	// 000-0000-0000

	//=====================================

	char name[3][15];			//	차은우
	int id[3];
	int age[3];
	char phoneNumber[3][14];	// 000-0000-0000
	char homephoneNumber[3][14];	// 000-0000-0000

	//=====================================
	Student   // 요런식으로 만들면 되겠네???
	{
		char name[15];			//	아이유
		int id;
		int age;
		char phoneNumber[14];	// 000-0000-0000
	}

	return 0;
}
*/
/*
//-------------------------------------

#include <stdio.h>

struct Student
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
};

int main()
{
	// 생성
	struct Student Human;   // 구조체의 변수 이름을 선언해서 사용해야 함!!  생성초기화 안되어있음.

	struct Student Human2;  

	struct Student Human3[100];

	// 초기 입력 = 초기화
	printf("이름: ");
	scanf_s("%s", Human.name, sizeof(Human.name));

	printf("학번: ");
	scanf_s("%d", &Human.id);

	printf("나이: ");
	scanf_s("%d", &Human.age);

	printf("전번: ");
	scanf_s("%s", Human.phoneNumber, sizeof(Human.phoneNumber));

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);

	return 0;
}
*/

/*
// 구조체 멤버의 초기화!!!  --> 객체지향프로그래밍에서 가장 처음에 무조건 해야하는것!! -- 초기화!! initialize , init, Set = reset.. create..

// 살짝 간편한 초기화..??
#include <stdio.h>

struct Student
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
};

int main()
{
	// 생성
	struct Student Human;   // 구조체의 변수 이름을 선언해서 사용해야 함!!  생성초기화 안되어있음.

	struct Student Human2;

	struct Student Human3[100];

	// 초기 입력 = 초기화
	printf("이름: ");
	scanf_s("%s", Human.name, sizeof(Human.name));

	printf("학번: ");
	scanf_s("%d", &Human.id);

	printf("나이: ");
	scanf_s("%d", &Human.age);

	printf("전번: ");
	scanf_s("%s", Human.phoneNumber, sizeof(Human.phoneNumber));

	printf("이름: ");
	scanf_s("%s", Human2.name, sizeof(Human2.name));

	printf("학번: ");
	scanf_s("%d", &Human2.id);

	printf("나이: ");
	scanf_s("%d", &Human2.age);

	printf("전번: ");
	scanf_s("%s", Human2.phoneNumber, sizeof(Human2.phoneNumber));

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human2.name, Human2.id, Human2.age, Human2.phoneNumber);

	return 0;
}
*/
/*
//================================================
#include <stdio.h>

struct Student
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
};

int main()
{
	// 생성 & 초기화.
	struct Student Human = { "안유진", 20250403, 20, "010-1101-1111" };
	struct Student Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human2.name, Human2.id, Human2.age, Human2.phoneNumber);

	return 0;
}
*/

/*
// typedef 를 이용한 구조체 선언.
#include <stdio.h>

typedef struct Student
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
}StudentData;    // StudentData == struct Student

int main()
{
	// 생성 & 초기화.
	//struct Student Human = { "안유진", 20250403, 20, "010-1101-1111" };
	//struct Student Human2 = { "장원영", 20250404, 19, "010-0001-1111" };
	StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human2.name, Human2.id, Human2.age, Human2.phoneNumber);

	return 0;
}
*/

/*
// 익명 구조체
#include <stdio.h>

typedef struct
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
}StudentData; 

int main()
{
	// 생성 & 초기화.
	//struct Student Human = { "안유진", 20250403, 20, "010-1101-1111" };
	//struct Student Human2 = { "장원영", 20250404, 19, "010-0001-1111" };
	StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human2.name, Human2.id, Human2.age, Human2.phoneNumber);

	return 0;
}
*/

/*
// 구조체 배열. -> 초기화? 

#include <stdio.h>

typedef struct
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000
}StudentData;

int main()
{
	// 생성 & 초기화.
	//StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	//StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	StudentData Human[3] = { {"안유진"}, {"장원영"}, {"아이유"} };   // 중요!!!! init!!!

	Human[0].age = 20;
	Human[1].age = 21;
	Human[2].age = 22;

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[0].name, Human[0].id, Human[0].age, Human[0].phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[1].name, Human[1].id, Human[1].age, Human[1].phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[2].name, Human[2].id, Human[2].age, Human[2].phoneNumber);

	return 0;
}
*/

/*
// 구조체 포인터!!!

#include <stdio.h>

typedef struct
{
	int id;
	int age;
}StudentData;

int main()
{
	StudentData User;
	StudentData* ptr;

	ptr = &User;

	User.id = 20250403;

	// 출력
	printf("===============================================================\n");
	printf(" 학번 : %d\n",User.id);

	(*ptr).id = 20250404;

	// 출력
	printf("===============================================================\n");
	printf(" 학번 : %d, 나이 : %d\n", User.id, User.age);

	(*ptr).age = 40;

	printf(" 학번 : %d, 나이 : %d\n", User.id, User.age);

	return 0;
}
*/

/*
// 구조체 포인터 #2  !!!  개선.

#include <stdio.h>

typedef struct
{
	int id;
	int age;
}StudentData;

int main()
{
	StudentData User;
	StudentData* ptr;

	ptr = &User;

	User.id = 20250403;

	// 출력
	printf("===============================================================\n");
	printf(" 학번 : %d\n", User.id);

	//(*ptr).id = 20250404;
	ptr->id = 20250404;

	// 출력
	printf("===============================================================\n");
	printf(" 학번 : %d, 나이 : %d\n", User.id, User.age);

	// (*ptr).age = 40;
	ptr->age = 40;

	printf(" 학번 : %d, 나이 : %d\n", User.id, User.age);

	return 0;
}
*/

// 중첩 구조체
/*
#include <stdio.h>

//typedef struct
//{
//	char name[15];			//	아이유
//	int id;
//	int age;
//	char phoneNumber[14];	// 000-0000-0000
//
//	char TeacherName[15];
//	int Tid;
//	int Tage;
//	char TphoneNumber[14];	
//
//}StudentData;

typedef struct
{
	char name[15];
	int id;
	int age;
	char phoneNumber[14];
}TeacherData;

typedef struct
{
	char name[15];
	int id;
	int age;
	char phoneNumber[14];
	TeacherData teacher;
}StudentData;

int main()
{
	StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	TeacherData Teacher;

	// 출력
	printf("===============================================================\n");
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human.name, Human.id, Human.age, Human.phoneNumber);
	printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human2.name, Human2.id, Human2.age, Human2.phoneNumber);

	Human.teacher.age = 50;

	Teacher.age = 30;

	return 0;
}

// 자기 참조 구조체  .. 

typedef struct
{
	int id;
	int age;
	struct StudentData* ptr;
}StudentData;
*/
//================================================
/*
// 구조체와 함수

#include <stdio.h>

typedef struct
{
	int id;
	int age;
}Student;

void Print_Student(Student s)
{
	s.id = 2025;
	s.age = 25;

	printf("학번 : %d, 나이 : %d\n", s.id, s.age);
}

int main()
{
	Student s;

	s.id = 20250404;
	s.age = 20;

	Print_Student(s);

	printf("학번 : %d, 나이 : %d\n", s.id, s.age);

	return 0;
}
*/
//---------------------------------------------------------
// reference 형태로 전환!!!
/*
#include <stdio.h>

typedef struct
{
	int id;
	int age;
}Student;

//void Print_Student(Student *s)
//{
//	(*s).id = 2025;
//	(*s).age = 25;
//
//	printf("학번 : %d, 나이 : %d\n", (*s).id, (*s).age);
//}

void Print_Student(Student* s)
{
	s->id = 2025;
	s->age = 25;

	printf("학번 : %d, 나이 : %d\n", s->id, s->age);
}

int main()
{
	Student s;

	s.id = 20250404;
	s.age = 20;

	Print_Student(&s);

	printf("학번 : %d, 나이 : %d\n", s.id, s.age);

	return 0;
}
*/
//---------------------------------------------------------
// 구조체 실습

// 구조체 배열을 이용하여 3명의 학생의 이름, 국어, 영어, 수학 점수를 입력.

// 이름은 최대 5글자(한글)까지 지원
// 각 점수는 0 ~ 100 까지의 점수
// 각 학생의 평균을 출력한다.

// 1. 평균은 소수점 아래 한자리 까지 출력.(안해도됨)
// 2. 평균을 구하는 부분은 함수로 작성. (reference 형태로)
// 3. 출력하는 부분은 함수로 하거나 main에서 해도됨.

// 구조체 선언
// {
//	 char name[40];
//	 int kor;
//	 int eng;
//	 int math;
//	 float avg;
// }

/*
#include <stdio.h>

typedef struct
{
	char name[11];	//	이름
	int kor;		//	국어
	int eng;		//	영어
	int math;		//	수학
	float avg;		//	평균
}Student;

// 평균 구하는 함수 (*를 이용한 데이터 전달 함수)
void avg(Student *_stu) 
{
	double sum = 0;		// 총합

	for (int i = 0; i < 3; i++)
	{
		sum = _stu[i].kor + _stu[i].eng + _stu[i].math;

		_stu[i].avg = sum / 3.0f;
	}
}

int main()
{
	// 데이터 선언
	Student stu[3] = {};

	// 입력
	for (int i = 0; i < 3; i++)
	{
		printf("이름을 넣어주세요 : ");			scanf_s("%s", &stu[i].name, sizeof(stu[i].name));
		printf("국어 점수를 넣어주세요 : ");		scanf_s("%d", &stu[i].kor);
		printf("영어 점수를 넣어주세요 : ");		scanf_s("%d", &stu[i].eng);
		printf("수학 점수를 넣어주세요 : ");		scanf_s("%d", &stu[i].math);
	}

	// 함수 호출
	avg(stu);

	// 출력
	for (int i = 0; i < 3; i++)
	{
		printf(" 이름 : %s, 평균 : %.1f \n", stu[i].name, stu[i].avg);
	}

	return 0;
}
*/