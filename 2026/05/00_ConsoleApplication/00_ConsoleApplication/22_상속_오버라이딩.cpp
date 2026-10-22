
/*
///////////////////////////////////////////////////////////////
// 멤버 함수 오버라이딩!! (overriding) = 덮어 씌우기

// -> 기초 클래스의 멤버함수를 직접 재정의 할수 있다!!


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

	void ShowPersonInfo();	// 파생 클래스에서 상속받은 멤버 함수의 재정의!!!
};

Student::Student(int _ID, const string& _name, int _age) : Person(_name, _age)
{
	schoolID = _ID;
}

void Student::ShowStudentInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

void Student::ShowPersonInfo()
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
학번은 20260406 입니다.
학번은 20260406 입니다.

*/


/*
//--------------------------------------
// 파생클래스에서 오버라이드 문제점

// - 포인터 변수를 사용할때 문제가 발생할수 있다.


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

	void ShowPersonInfo();	// 파생 클래스에서 상속받은 멤버 함수의 재정의!!!
};

Student::Student(int _ID, const string& _name, int _age) : Person(_name, _age)
{
	schoolID = _ID;
}

void Student::ShowStudentInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

void Student::ShowPersonInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

//--------------------------------------------

int main()
{
	//// 기본.
	//Person person("안유진", 20);
	//person.ShowPersonInfo();

	//// 파생
	//Student Jang(20260406, "장원영", 20);
	//Jang.ShowPersonInfo();
	//Jang.ShowStudentInfo();

	// 문제
	Person* ptr_person;

	Person IU("아이유", 32);
	Student sul(20260406, "설윤", 22);

	ptr_person = &IU;
	ptr_person->ShowPersonInfo();
	ptr_person = &sul;
	ptr_person->ShowPersonInfo();


	return 0;
}

// 결과
아이유의 나이는 32세 입니다.
설윤의 나이는 22세 입니다.

// 원하는 결과
아이유의 나이는 32세 입니다.
학번은 20260406 입니다.

// 컴파일러는 실제로 가리키는 객체의 바료형을 기준으로 하지 않는다.
// 포인터 변수의 자료형을 기준으로 판단!!


// 상속 오버라이딩 (Inheritance Overriding) - 재정의. 덮어쓰기
// 
// 부모 클래스에서 이미 정의된 함수를 같은 이름으로 자식 클래스에서 재정의 하는것을 말한다.

*/


/*
////////////////////////////////////
// 가상함수!!!

// 실제로 가리키는 객체의 자료형을 기준으로 하고 싶을때 !!  Virtual 키워드를 사용한다.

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
	// 부모 클래스 & 자식 클래스에도 오버라이딩 되는 함수에 virtual 다 추가!!
	virtual void ShowPersonInfo();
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

	// 부모 클래스 & 자식 클래스에도 오버라이딩 되는 함수에 virtual 다 추가!!
	//virtual void ShowPersonInfo();	// 파생 클래스에서 상속받은 멤버 함수의 재정의!!!
	void ShowPersonInfo();	// virtual 생략 가능!! 자동으로 virtual이 적용됨.
};

Student::Student(int _ID, const string& _name, int _age) : Person(_name, _age)
{
	schoolID = _ID;
}

void Student::ShowStudentInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

void Student::ShowPersonInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

//--------------------------------------------

int main()
{
	//// 기본.
	//Person person("안유진", 20);
	//person.ShowPersonInfo();

	//// 파생
	//Student Jang(20260406, "장원영", 20);
	//Jang.ShowPersonInfo();
	//Jang.ShowStudentInfo();

	// 문제
	Person* ptr_person;

	Person IU("아이유", 32);
	Student sul(20260406, "설윤", 22);

	ptr_person = &IU;
	ptr_person->ShowPersonInfo();
	ptr_person = &sul;		// 개발자의 생각. 자식 클래스를 사용 하고 싶다아아아!~!
	ptr_person->ShowPersonInfo();

	// 클래스 포인터 : 몬스터

	// 몬스터 이동. 공격. 죽음..

	// 몬스터.기본공격()
	// 몬스터 = 고블린.방망이();
	// 몬스터 = 드래곤.브레스();

	return 0;
}

// 결과
아이유의 나이는 32세 입니다.
학번은 20260406 입니다.
*/



/*
//-------------------------

// 물려받은 자식 클래스만 사용하는 경우가 잦아짐!!
// 자식 클래스만 반드시!! 재정의(오버라이드) 해야하는 경우로 만들기..

// 순수 가상 함수 (Pure Virtual Function)

// 함수의 선언만 있고 정의(구현)은 없다.
// 자식 클래스에서 반드시!! 재정의 해야함!!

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
	// 부모 클래스 & 자식 클래스에도 오버라이딩 되는 함수에 virtual 다 추가!!
	virtual void ShowPersonInfo() = 0;  // Pure!! 자식이 반드시 재정의 해야함.
};

Person::Person(const string& _name, int _age)
{
	name = _name;
	age = _age;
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

	// 부모 클래스 & 자식 클래스에도 오버라이딩 되는 함수에 virtual 다 추가!!
	//virtual void ShowPersonInfo();	// 파생 클래스에서 상속받은 멤버 함수의 재정의!!!
	void ShowPersonInfo();	// virtual 생략 가능!! 자동으로 virtual이 적용됨.
};

Student::Student(int _ID, const string& _name, int _age) : Person(_name, _age)
{
	schoolID = _ID;
}

void Student::ShowStudentInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

void Student::ShowPersonInfo()
{
	cout << "학번은 " << schoolID << " 입니다." << endl;
}

//--------------------------------------------

int main()
{
	//// 기본.
	//Person person("안유진", 20);
	//person.ShowPersonInfo();

	//// 파생
	//Student Jang(20260406, "장원영", 20);
	//Jang.ShowPersonInfo();
	//Jang.ShowStudentInfo();

	// 문제
	Person* ptr_person;
	
	//Person a;					// ?? 생성이 안됨!!!!
	//Person IU("아이유", 32);   // ?? 생성이 안됨!!!!

	ptr_person = new Student(20260406, "설윤", 22);

	//Student sul(20260406, "설윤", 22);

//	ptr_person = &IU;
//	ptr_person->ShowPersonInfo();
//	ptr_person = &sul;		// 개발자의 생각. 자식 클래스를 사용 하고 싶다아아아!~!


	ptr_person->ShowPersonInfo();

	// 클래스 포인터 : 몬스터

	// 몬스터 이동. 공격. 죽음..

	// 몬스터.기본공격()
	// 몬스터 = 고블린.방망이();
	// 몬스터 = 드래곤.브레스();

	return 0;
}
*/

/*
//------------------------------------------
// 다중 상속 (안쓰는게 제일 좋음)

#include <iostream>
using namespace std;

class ParantOne {
public:
	void FuncOne()
	{
		cout << "ParantOne" << endl;
	}
};

class ParantTwo {
public:
	void FuncTwo()
	{
		cout << "ParantTwo" << endl;
	}
};

class Child : public ParantOne, public ParantTwo
{
public:
	void FuncChild()
	{
		FuncOne();
		FuncTwo();
	}
};

int main()
{
	Child c;

	c.FuncChild();
	c.FuncOne();
	c.FuncTwo();

	return 0;
}
*/


/*
//------------------------------------------
// 다중 상속  (함수명이 같을 경우??)

#include <iostream>
using namespace std;

class ParantOne {
public:
	void FuncOne()
	{
		cout << "ParantOne" << endl;
	}
	void Func()
	{
		cout << "ParantOne->Func" << endl;
	}
};

class ParantTwo {
public:
	void FuncTwo()
	{
		cout << "ParantTwo" << endl;
	}
	void Func()
	{
		cout << "ParantTwo->Func" << endl;
	}
};

class Child : public ParantOne, public ParantTwo
{
public:
	void FuncChild()
	{
		FuncOne();
		FuncTwo();
	}
};

int main()
{
	Child c;

	c.FuncChild();
	c.FuncOne();
	c.FuncTwo();

	c.Func();	// 모호함?? 개발자의 의도를 알 수 없음. (컴파일러가..)

	return 0;
}
*/