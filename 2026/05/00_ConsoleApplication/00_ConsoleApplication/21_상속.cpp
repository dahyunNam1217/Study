/*
// 파생 클래스

// 상속(inheritance)

// 클래스 상속 (class inheritance)
// 클래스의 모든 멤버 변수와 멤버 함수를 물려받아, 새로운 클래스를 작성하는 것.

기존에 정의 되어있는 클래스.

기초 클래스 (base class)
부모 클래스 (parent class)
상위 클래스 (super class)

상속을 통해 새롭게 작성되는 클래스.

파생 클래스 (derived class)
자식 클래스 (child class)
하위 클래스 (sub class)

// 파생 클래스 (문법)
class 파생클래스이름 : 접근제어지시자 기초클래스이름[,접근제어지시자 기초클래스이름,...]
{
	// 파생클래스 멤버..
};

상속받는 기초 클래스가 하나면 단일상속 (single Inheritance)
상속받는 기초 클래스가 여러개면 다중상속(multiple Inheritance)
*/


/*
#include <iostream>
using namespace std;

//--------------------------------------------
// 사람의 정보
class Person
{
private:
	string name;
	int age;
public:
	Person(const string& _name, int _age);
	void ShowPersonInfo();
};

Person::Person(const string& _name, int _age)
{
	name = _name;
	age = _age;
}

void Person::ShowPersonInfo()
{
	cout << name << "의 나이는 " << age << "세 입니다." << endl;
}

//--------------------------------------------
// 학생의 정보 + 사람의 정보
class Student : public Person
{
private:
	int schoolID;
public:
	Student(int _ID, const string& _name, int _age);
	void ShowStudentInfo();
};

Student::Student(int _ID, const string& _name, int _age) : Person (_name, _age)
{
	schoolID = _ID;
}

void Student::ShowStudentInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

//--------------------------------------------

int main()
{
	//// 기본.
	//Person person("안유진", 20);
	//person.ShowPersonInfo();

	// 파생
	Student Jang(20260406, "장원영", 20);
	Jang.ShowPersonInfo();
	Jang.ShowStudentInfo();

	return 0;
}

// 결과
장원영의 나이는 20세 입니다.
학번은 20260406 입니다.
*/


