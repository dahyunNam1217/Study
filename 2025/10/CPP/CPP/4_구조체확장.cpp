
 // C의 구조체..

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


/*
// C++의 구조체..

#include <iostream>

using namespace std;

struct StudentData
{
	char name[15];			//	아이유
	int id;
	int age;
	char phoneNumber[14];	// 000-0000-0000

	void Show()
	{
		//printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[0].name, Human[0].id, Human[0].age, Human[0].phoneNumber);
		cout << " 이름 : " << name;
		cout << " 학번 : " << id;
		cout << " 나이 : " << age;
		cout << " 전화번호 : " << phoneNumber << endl;
	}
};		// 구조체 뒤에 세미클론이 와야함.

int main()
{
	// 생성 & 초기화.
	//StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	//StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	StudentData Human[3] = { {"안유진"}, {"장원영"}, {"아이유"} };   // 중요!!!! init!!!

	Human[0].age = 20;
	Human[1].age = 21;
	Human[2].age = 22;

	//// 출력
	//printf("===============================================================\n");
	//printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[0].name, Human[0].id, Human[0].age, Human[0].phoneNumber);
	//printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[1].name, Human[1].id, Human[1].age, Human[1].phoneNumber);
	//printf(" 이름 : %s, 학번 : %d, 나이 : %d, 전화번호 : %s\n", Human[2].name, Human[2].id, Human[2].age, Human[2].phoneNumber);

	Human[0].Show();
	Human[1].Show();
	Human[2].Show();

	Human[0].age = 100;

	Human[0].Show();

	return 0;
}
*/

// 접근 제어 지시자!!
// public:  어디서든 접근이 가능합니다. 
// private:	외부에서 접근이 불가능 합니다.
// protected: 외부에서 접근이 가능하나, 상속된 파생 객체(클래스)에서는 접근이 허용된다.

/*
#include <iostream>
using namespace std;

struct Student
{
private:
	const char* name;
	int id;
	int age;
	const char* phoneNumber;

public:
	int age2;

	// set() --> save, get() --> load : 형태로 시작되는 함수!!

	void SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber)
	{
		name = _name;
		id = _id;
		age = _age;
		phoneNumber = _phoneNumber;
	}

	void ShowInfo()
	{
		cout << " 이름 : " << name;
		cout << " 학번 : " << id;
		cout << " 나이 : " << age;
		cout << " 전화번호 : " << phoneNumber << endl;
	}

	int Getid()
	{
		return id;
	}
};

int main()
{
	//StudentData Human = { "안유진", 20250403, 20, "010-1101-1111" };
	//StudentData Human2 = { "장원영", 20250404, 19, "010-0001-1111" };

	Student s;

	//s.ShowInfo();   // 객체 초기화전에 객체가 사용 되어지면 안됨!!! -> 객체지향 프로그램의 원칙.

	// s.id = 20250418;  // 안됨!!
	s.SetInfo("안유진", 20250403, 20, "010-1101-1111");   // 초기화..

	s.ShowInfo();			// 객체 사용 부분.

	//s.id = 20250418;   // 안됨!!
	s.age2 = 40;		// 가능!! -> public 영역이면 가능.

	return 0;
}
*/


