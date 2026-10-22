
// 객체 배열 (Object Array)
/*
#include <iostream>
using namespace std;

class Student
{
private:
	int age;
	char name[10];
	int schoolID;
public:
	Student() { cout << "생성자 호출!" << endl; }
	~Student() { cout << "소멸자 호출!" << endl; }

	void SetInfo(char* _name, int _age, int _schoolID)
	{
		strcpy(name, _name);
		age = _age;
		schoolID = _schoolID;
	}

	void GetInfo()
	{
		cout << "이름 : " << name << endl;
		cout << "나이 : " << age << endl;
		cout << "학번 : " << schoolID << endl;
	}
};

int main()
{
	Student stu[3];

	char name[10];
	int age, schoolID;

	// 입력
	for(int i = 0; i < 3 ; i++)
	{
		cin >> name >> age >> schoolID;
		stu[i].SetInfo(name, age, schoolID);
	}

	// 출력
	for (int i = 0; i < 3; i++)
	{
		stu[i].GetInfo();
	}

	return 0;
}
*/

//-----------------------------------------------
// 생성자 멤버 이니셜라이즈
/*

#include <iostream>
using namespace std;

class Student
{
private:
	int age;
	char name[10];
	int schoolID;
public:
	Student() { cout << "생성자 호출!" << endl; }
	~Student() { cout << "소멸자 호출!" << endl; }

	Student(char* _name, int _age, int _schoolID) : age(_age), schoolID(_schoolID)
	{
		strcpy(name, _name);

		cout << "Student(char* _name, int _age, int _schoolID) : age(_age), schoolID(_schoolID) 생성자 호출!" << endl;
	}

	void GetInfo()
	{
		cout << "이름 : " << name << endl;
		cout << "나이 : " << age << endl;
		cout << "학번 : " << schoolID << endl;
	}
};

int main()
{
	//  생성 + 초기화.
	Student stu[3] 
		= {  Student("안유진", 22, 20250400), Student("장원영", 23, 20250444) ,Student("레이", 24, 20250455) };

	// 출력
	for (int i = 0; i < 3; i++)
	{
		stu[i].GetInfo();
	}

	return 0;
}
*/

/*
// 객체 포인터 배열 (Object Pointer Array)

// 클래스명 * 객체명[크기]

#include <iostream>
using namespace std;

class Student
{
private:
	int age;
	char name[10];
	int schoolID;
public:
	Student() { cout << "생성자 호출!" << endl; }
	~Student() { cout << "소멸자 호출!" << endl; }

	Student(char* _name, int _age, int _schoolID) : age(_age), schoolID(_schoolID)
	{
		strcpy(name, _name);

		cout << "Student(char* _name, int _age, int _schoolID) : age(_age), schoolID(_schoolID) 생성자 호출!" << endl;
	}

	void GetInfo()
	{
		cout << "이름 : " << name << endl;
		cout << "나이 : " << age << endl;
		cout << "학번 : " << schoolID << endl;
	}
};

int main()
{
	Student* stu[3];

	char name[10];
	int age, schoolID;

	
	for (int i = 0; i < 3; i++)
	{
		cin >> name >> age >> schoolID;

		//stu[i].SetInfo(name, age, schoolID);

		stu[i] = new Student(name, age, schoolID);
	}		

	// 출력
	for (int i = 0; i < 3; i++)
	{
		// stu[i].GetInfo();
		// (*stu[i]).GetInfo();

		stu[i]->GetInfo();
	}

	// 삭제!! 중요!!
	delete stu[0];
	delete stu[1];
	delete stu[2];

	return 0;
}
*/

/*
// this 포인터 (자기 참조 포인터)

#include <iostream>
using namespace std;

class MyClass {
private:
	int num1;
	int num2;
public:
	//MyClass(int num1, int num2)   // 문제 발생!!
	//{
	//	num1 = num1;
	//	num2 = num2;
	//}

	//MyClass(int num1, int num2) : num1(num1), num2(num2) {}  //  해결!!

	MyClass(int num1, int num2)   // 문제 발생!!
	{
		this->num1 = num1;
		this->num2 = num2;
	}

	void GetInfo()
	{
		cout << " num1 : " << num1 << endl;
		cout << " num2 : " << num2 << endl;
	}

};

int main()
{
	MyClass mc(10, 20);

	mc.GetInfo();

	return 0;
}
*/