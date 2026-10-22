
// 상속 (Inheritance)

/*
class 부모클래스명
{
	//.....
};

class 자식클래스명 : 접근제한자 부모클래스명
{
	//.....
};
*/

//----------------------------------------------------
// 멤버 초기화 (이니셜라이저 : Member Initializer)
/*
#include <iostream>
using namespace std;

class memInit {
private:
	int num1;
	int num2;
public:
	memInit(int num1, int num2)   // 인자 이름이 같은경우 초기화 문제 발생!!!
	{
		num1 = num1;
		num2 = num2;
	}

	void ShowInfo()
	{
		cout << num1 << " , " << num2 << endl;
	}
};

int main()
{
	memInit mi(50, 70);

	mi.ShowInfo();

	return 0;
}
*/
//--------------------------------
/*
#include <iostream>
using namespace std;

class memInit {
private:
	int num1;
	int num2;
public:
	memInit(int _num1, int _num2)   // 인자 이름이 같은경우 초기화 문제 발생!!!
	{
		num1 = _num1;
		num2 = _num2;
	}

	void ShowInfo()
	{
		cout << num1 << " , " << num2 << endl;
	}
};

int main()
{
	memInit mi(50, 70);

	mi.ShowInfo();

	return 0;
}
*/
/*
#include <iostream>
using namespace std;

class memInit {
private:
	int num1;
	int num2;
public:
	//memInit(int _num1, int _num2) : num1(_num1), num2(_num2)	{	}  // 초기화 성공!!

	memInit(int num1, int num2) : num1(num1), num2(num2) {}  // 초기화 성공!!   num1(num1)  num1 = num1

	void ShowInfo()
	{
		cout << num1 << " , " << num2 << endl;
	}
};

int main()
{
	memInit mi(50, 70);

	mi.ShowInfo();

	return 0;
}
*/


//--------------------------------------------------
/*
#include <iostream>
using namespace std;

class Human {
private:
	int age;
	char name[10];
	char hobby[20];
public:
	Human(int _age, char* _name, char* _hobby)
	{
		age = _age;
		strcpy(name, _name);
		strcpy(hobby, _hobby);
	}

	void getup() { cout << "기상!!" << endl; }
	void sleep() { cout << "취침!!" << endl; }
	void eat() { cout << "식사!!" << endl; }

	void ShowInfo()
	{
		cout << "이름 : " << name << endl;
		cout << "나이 : " << age << endl;
		cout << "취미 : " << hobby << endl;
	}
};

class Student : public Human
{
private:
	char schoolName[30];
public:
	Student(int _age, char* _name, char* _hobby, char* _schoolName) : Human(_age, _name, _hobby)
	{
		strcpy(schoolName, _schoolName);
	}

	void SchoolInfo()
	{
		cout << "학교 : " << schoolName << endl;
	}
};

int main()
{
	Student stu(20, "김철수", "게임", "대학교");

	stu.SchoolInfo();

	stu.eat();
	stu.sleep();
	stu.getup();

	stu.ShowInfo();

	//stu.age = 100;	//	당연히 안됨!!

	return 0;
}
*/

/*
상위 클래스 (예:Human)   : 하위 클래스 (예:Student)

부모 (Parent) 클래스     : 자식 (Child) 클래스

슈퍼 (Super) 클래스      : 서브 (Sub) 클래스

기본 (Base) 클래스       : 유도 (Derived) 클래스
*/



// private, public, protected 상속!!
/*
#include <iostream>
using namespace std;

class Parent {
private:
	int num1;
public:
	int num2;
protected:
	int num3;
};

class Child : private Parent {};

int main()
{
	Child ch;

	cout << ch.num1 << endl;	//	error!!
	cout << ch.num2 << endl;	//	error!!
	cout << ch.num3 << endl;	//	error!!
}
*/
//------------------------------------------
/*
#include <iostream>
using namespace std;

class Parent {
private:
	int num1;
public:
	int num2;
protected:
	int num3;
};

class Child : protected Parent {};

int main()
{
	Child ch;

	cout << ch.num1 << endl;	//	error!!
	cout << ch.num2 << endl;	//	error!!
	cout << ch.num3 << endl;	//	error!!
}
*/
//------------------------------------------
/*
#include <iostream>
using namespace std;

class Parent {
private:
	int num1;
public:
	int num2;
protected:
	int num3;
};

class Child : public Parent {};

int main()
{
	Child ch;

	cout << ch.num1 << endl;	//	error!!
	cout << ch.num2 << endl;	//	OK!!
	cout << ch.num3 << endl;	//	error!!
}

// 접근 범위로 보면.
// private < protected < public
*/