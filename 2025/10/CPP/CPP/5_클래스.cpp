/*
// 클래스 (Class)

// C 언어에서는 구조체, 포인터
// C++ 언어에서는 클래스!!

객체 지향 프로그래밍 (OOP)     Object Oriented Programming

실세계의 사물을 추상화(abstrection) 하고
캡슐화:은익화(Encapsulation) 하며
계층 구조는 상속(Inheritance)을 시키며
부모와 다른 자식의 특성, 행위는 다형성(Polymophism)으로 구현.

객체(object) = 물건, 물체

인스턴스(Instance)란?    객체의 또다른 표현!!

  클래스 = 붕어빵틀!!

  인스턴스 = 붕어빵!!

C에서 보았던 struct ==> C++ class 라고 해도 무방하다..(조금 다름!!)
*/

/*
클래스 원형!!

class 클래스명
{
	// 멤버 변수(상태), 멤버 함수(행동)
};
*/

/*
#include <iostream>

using namespace std;

class Student
{
private:
	const char* name;
	int id;
	int age;
	const char* phoneNumber;

public:
	int age2;

public:
	void SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber);  // 초기화..
	void ShowInfo();
	
	// 출력..
	int GetId() { return id; }

	// 입력
	void SetId(int _NewId);
};

void Student::SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber)
{
	name = _name;
	id = _id;
	age = _age;
	phoneNumber = _phoneNumber;
}

void Student::ShowInfo()
{
	cout << " 이름 : " << name;
	cout << " 학번 : " << id;
	cout << " 나이 : " << age;
	cout << " 전화번호 : " << phoneNumber << endl;
}

void Student::SetId(int _NewId)
{
	id = _NewId;
}

int main()
{
	Student s;

	s.SetInfo("안유진", 20250403, 20, "010-1101-1111");   // 초기화..

	s.ShowInfo();			// 객체 사용 부분.

	//s.id = 20250418;		// 안됨!!
	s.age2 = 40;			// 가능!! -> public 영역이면 가능.

	s.SetId(20250421);		// 학번 변경

	s.ShowInfo();

	return 0;
}
*/