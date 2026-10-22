
// 생성자.. (Cunstructor)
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
	Student();			//  <--  생성자!!!
	void SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber);  // 초기화..
	void ShowInfo();

	// 출력..
	int GetId() { return id; }

	// 입력
	void SetId(int _NewId);
};

Student::Student()
{
	cout << "Student::Student() Called!!" << endl;
}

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

// 소멸자.. (Destructor)

/*
// 소멸자는 객체 소멸시에 호출!!!

class 클래스명
{
public:
	~클래스명() < --소멸자!!
	{
		// .. 소멸시에 구동!!
	}
	//...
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
	Student();			//  <--  생성자!!!
	~Student();			//	<--  소멸자!!!

	void SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber);  // 초기화..
	void ShowInfo();

	// 출력..
	int GetId() { return id; }

	// 입력
	void SetId(int _NewId);
};

Student::Student()
{
	cout << "Student::Student() Called!!" << endl;
}

Student::~Student()
{
	cout << "Student::~Student() Called!!" << endl;
}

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


// 클래스 생성시 함수 오버로딩!!!  --> 초기화를 안전하게 하기위함.
/*
Student s;
s.set(10);

int a;
a = 10;

int a = 10;

Student s.set(10);   // 객체 생성시 초기화도 한번에!!! 에러율 감소!!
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
	Student();			//  <--  생성자!!!
	Student(const char* _name, int _id, int _age, const char* _phoneNumber);	//  <--  생성자 오버로딩!!!
	Student(int _id, int _age);			// 생성자 뉴타입!!

	~Student();			//	<--  소멸자!!!

	void SetInfo(const char* _name, int _id, int _age, const char* _phoneNumber);  // 초기화..
	void ShowInfo();

	// 출력..
	int GetId() { return id; }

	// 입력
	void SetId(int _NewId);
};

Student::Student()		// 생성자!!  #1
{
	cout << "Student::Student() Called!!" << endl;
}

Student::Student(const char* _name, int _id, int _age, const char* _phoneNumber)	//	생성자 + 초기화   #2
{
	name = _name;
	id = _id;
	age = _age;
	phoneNumber = _phoneNumber;

	cout << "Student::Student(const char* _name, int _id, int _age, const char* _phoneNumber) Called!!" << endl;
}

Student::Student(int _id, int _age)	//	생성자 #3
{
	id = _id;
	age = _age;

	cout << "Student::Student(int _id, int _age) Called!!" << endl;
}

Student::~Student()
{
	cout << "Student::~Student() Called!!" << endl;
}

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
	//Student s;
	//s.SetInfo("안유진", 20250403, 20, "010-1101-1111");   // 초기화..

	Student s("안유진", 20250403, 20, "010-1101-1111");

	s.ShowInfo();			// 객체 사용 부분.

	//s.id = 20250418;		// 안됨!!
	s.age2 = 40;			// 가능!! -> public 영역이면 가능.

	s.SetId(20250421);		// 학번 변경

	s.ShowInfo();

	return 0;
}
*/

//------------------------------------------------------------------
// 복사 생성자.. (Copy Constructor)

/*
//Orc orc1("오크", 100, 255, 100, 70, 70, 80, 65, 20 );   // 생성자 + 초기화..
//Orc orc2("오크", 100, 255, 100, 70, 70, 80, 65, 20 );
//Orc orc3("오크", 100, 255, 100, 70, 70, 80, 65, 20);
//Orc orc3(orc1);	// 복사 생성자.
//Orc orc4(orc1);
//Orc orc5(orc1);

// 언어 스타일!!
#include <iostream>

using namespace std;

int main()
{
	//int a;
	//a = 40;

	int a = 40;		//  C 언어 스타일 초기화.
	int b(50);		//	C++ 언어 스타일 초기화. (생성 + 초기화데이터 적용)  int b = 50; 와 같음.

	cout << "a:" << a << " b:" << b << endl;

	return 0;
}
*/
//---------------------------------

/*
#include <iostream>
using namespace std;

class myClass
{
private:
	int num1;
	int num2;
public:
	myClass(int a, int b)
	{
		num1 = a;
		num2 = b;
	}

	void ShowData()
	{
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}
};

int main()
{
	myClass mc1(50, 40);
	mc1.ShowData();

	myClass mc2 = mc1;		//	myClass mc2(mc1); 와 같다..
	mc2.ShowData();

	return 0;
}

// 멤버별 복사가 이루어지는 방식을 "얕은 복사(Shallow Copy)" 라고 한다. --> 문제점이 존재함!!
*/

/*
//--------------------------------------------------
// 얕은 복사의 문제점, 그리고 깊은 복사(Deep Copy)

// 문제점 파악!!  ==> 메모리 할당을 해보면 알 수 있음.

#include <iostream>
using namespace std;

#define _CRT_SECURE_NO_WARNINGS

class myClass
{
private:
	char* str;
public:
	myClass(const char* aStr)
	{
		str = new char[strlen(aStr) + 1];
		strcpy(str, aStr);

		cout << " myClass(const char* aStr) Called!!" << endl;
	}

	~myClass()
	{
		delete[] str;

		cout << " ~myClass() Called!!" << endl;
	}

	void ShowData()
	{
		cout << " str: " << str << endl;
	}
};

//int main()
//{
//	myClass mc1("MYCLASS!!!");
//
//	mc1.ShowData();   
//
//	return 0;    // 문제 없음!!!
//}

int main()
{
	myClass mc1("MYCLASS!!!");
	mc1.ShowData();

	//myClass mc2 = mc1;
	myClass mc2(mc1);

	mc2.ShowData();

	return 0;
}
*/

/*
// (해결) 깊은 복사!!!  --> 참조 생성 이용.

#include <iostream>
using namespace std;

#define _CRT_SECURE_NO_WARNINGS

class myClass
{
private:
	char* str;
public:
	myClass(const char* aStr)
	{
		str = new char[strlen(aStr) + 1];
		strcpy(str, aStr);

		cout << " myClass(const char* aStr) Called!!" << endl;
	}

	myClass(const myClass& mc)
	{
		str = new char[strlen(mc.str) + 1];
		strcpy(str, mc.str);

		cout << " myClass(const myClass& mc) Called!!" << endl;
	}

	~myClass()
	{
		delete[] str;

		cout << " ~myClass() Called!!" << endl;
	}

	void ShowData()
	{
		cout << " str: " << str << endl;
	}

	void SetData(const char* aStr)
	{
		strcpy(str, aStr);
	}

};

int main()
{
	myClass mc1("MYCLASS!!!");
	mc1.ShowData();

	//myClass mc2 = mc1;
	myClass mc2(mc1);

	mc2.ShowData();

	mc1.SetData("AAA");
	mc2.SetData("BBB");

	mc1.ShowData();
	mc2.ShowData();

	return 0;
}
*/