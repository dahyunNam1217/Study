
// 연산자 오버로딩 (Operator Overloading)

// 연산자를 여러 방식으로 사용(오버로딩) >> <<  < >   ++   -- + , 1 + 1, a + a = aa
/*
#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}
};

int main()
{
	NUMBOX nb1(10, 20);
	NUMBOX nb2(5, 2);
	// 프로그래머의 의도!! 객체 두개를 더해서 하나로 만들고 싶음!!  // 당연히 안됨!!
	NUMBOX result = nb1 + nb2;

	nb1.ShowNumber();
	nb2.ShowNumber();

	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	return 0;
}
*/


//----------------------------------
// 합의?  논의?  해결!!  -->  커스텀으로 만들어서 해결하도록 해결안을 도입!!
/*
#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}

	NUMBOX operator+(NUMBOX& ref)
	{
		return NUMBOX(num1 + ref.num1, num2 + ref.num2);
	}
};

int main()
{
	NUMBOX nb1(10, 20);
	NUMBOX nb2(5, 2);

	// 프로그래머의 의도!! 객체 두개를 더해서 하나로 만들고 싶음!!
	NUMBOX result = nb1 + nb2;
	//NUMBOX result = nb1.operator+(nb2);    	// nb1 + nb2 = nb1.operator+(nb2) 같은거다.

	nb1.ShowNumber();
	nb2.ShowNumber();

	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	return 0;
}
*/

//--------------------------------
// 피 연산자가 다른 경우!!

/*
#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}

	NUMBOX operator+(int num)
	{
		return NUMBOX(num1 + num, num2 + num);
	}
};

int main()
{
	NUMBOX nb1(10, 20);

	// 프로그래머의 의도!! 객체에다 정수를 더하고 싶음!!  // 잘됨!!
	NUMBOX result = nb1 + 10;
	
	nb1.ShowNumber();	

	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	return 0;
}
*/

//----------------------
/*
#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}

	NUMBOX operator+(int num)
	{
		return NUMBOX(num1 + num, num2 + num);
	}
};

int main()
{
	NUMBOX nb1(10, 20);


	// 프로그래머의 의도!! 객체에다 정수를 더하고 싶음!!    // 가능!!  (규칙 + 순서)
	NUMBOX result = nb1 + 10;

	// 프로그래머의 의도!! 정수에다 객체를 더하고 싶음!		// 불가능?  --> 전역함수를 통한 오버로딩으로 해결..
	NUMBOX result = 10 + nb1;    


	nb1.ShowNumber();

	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	return 0;
}
*/


//----------------------
// 전역 함수 오버로딩

/*
// - 멤버함수를 통한 오버로딩

// 객체.operator+(피연산자)
// 객체 + 피연산자


// - 전역함수를 통한 오버로딩

// operator+(피연산자, 피연산자)
// 피연산자 + 피연산자

// 피연산자 + 피연산자 = operator+(피연산자, 피연산자)

#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}

	NUMBOX operator+(int num)
	{
		return NUMBOX(num1 + num, num2 + num);
	}

	friend NUMBOX operator+(int num, NUMBOX ref);
};

NUMBOX operator+(int num, NUMBOX ref)
{
	ref.num1 += num;
	ref.num2 += num;

	return ref;
}

int main()
{
	NUMBOX nb1(10, 20);


	// 프로그래머의 의도!! 객체에다 정수를 더하고 싶음!!    // 가능!!  (규칙 + 순서)
	NUMBOX result = nb1 + 10;

	nb1.ShowNumber();
	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	// 프로그래머의 의도!! 정수에다 객체를 더하고 싶음!		// 불가능?  --> 전역함수를 통한 오버로딩으로 해결..
	result = 10 + nb1;

	nb1.ShowNumber();
	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	// 객체 앞뒤로 더하기..
	result = 10 + nb1 + 10;

	nb1.ShowNumber();
	result.ShowNumber();	// 더해진 값이 나오도록 하고싶다아아아~~

	return 0;
}
*/

/*
//----------------------------------------------
// 단항 연산자 오버로딩

// a += b; a -= b;
// a++; b++; ++a; ++b;  // 사용 빈도가 높음..!!

#include <iostream>
using namespace std;

class NUMBOX {
private:
	int num1, num2;
public:
	NUMBOX() {}			// 기본 생성자 추가!!
	NUMBOX(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowNumber() {
		cout << " num1:" << num1 << " num2:" << num2 << endl;
	}

	NUMBOX operator++()		// 전위 증가.
	{
		num1 += 1;
		num2 += 1;
		return *this;
	}

	NUMBOX operator++(int)	// 후위 증가.
	{
		NUMBOX temp(*this);
		num1 += 1;
		num2 += 1;
		return temp;
	}	
};


int main()
{
	NUMBOX nb1(10, 20);
	NUMBOX nb2;

	nb2 = nb1;
	nb2.ShowNumber();
	nb1.ShowNumber();

	nb2 = nb1++;		//	nb++ = operator++(int)		//	후위증가 연산
	nb2.ShowNumber();
	nb1.ShowNumber();

	nb2 = ++nb1;		//	++nb = nb.operator++()		//	전위증가 연산
	nb2.ShowNumber();
	nb1.ShowNumber();

	return 0;
}
*/

//---------------------------------------------------------
// 대입 연산자 오버로딩 (얕은 복사과 깊은 복사에 대한 고찰!!)

/*
#include <iostream>
using namespace std;

class A {
private:
	int num1, num2;
public:
	A() {}	//	디폴트 생성자
	A(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowData() { cout << num1 << " , " << num2 << endl; }
};

class B {
private:
	int num1, num2;
public:
	B() {}	//	디폴트 생성자
	B(int num1, int num2) : num1(num1), num2(num2) {}

	void ShowData() { cout << num1 << " , " << num2 << endl; }
};

int main()
{
	A a1(10, 50);
	A a2;

	B b1(10, 20);
	B b2;

	a2 = a1;
	b2 = b1;

	a2.ShowData();
	b2.ShowData();

	return 0;
}
*/

/*
// 대입 에러 상황..   소멸시 에러!!!!

#include <iostream>
using namespace std;

#define _CRT_SECURE_NO_WARNINGS

class Student
{
private:
	char* name;
	int age;
public:
	Student(const char* name, int age) : age(age)
	{
		this->name = new char[10];
		strcpy(this->name, name);

		cout << " Student(const char* name, int age) : age(age) Called!!" << endl;
	}

	~Student()
	{
		delete[] name;

		cout << " ~Student() Called!!" << endl;
	}

	void ShowData()
	{
		cout << " 이름: " << name << endl;
		cout << " 나이: " << age << endl;
	}
};

int main()
{
	Student stu1("양관식", 20);
	Student stu2("아이유", 25);

	stu2 = stu1;

	stu1.ShowData();
	stu2.ShowData();

	return 0;
}
*/

/*
// 해결!! (깊은복사 -> 오퍼레이터)

#include <iostream>
using namespace std;

#define _CRT_SECURE_NO_WARNINGS

class Student
{
private:
	char* name;
	int age;
public:
	Student(const char* name, int age) : age(age)
	{
		this->name = new char[10];
		strcpy(this->name, name);

		cout << " Student(const char* name, int age) : age(age) Called!!" << endl;
	}

	~Student()
	{
		delete[] name;

		cout << " ~Student() Called!!" << endl;
	}

	void ShowData()
	{
		cout << " 이름: " << name << endl;
		cout << " 나이: " << age << endl;
	}

	Student& operator=(Student& ref)
	{
		delete[] name;
		name = new char[10];
		strcpy(name, ref.name);
		age = ref.age;
		return *this;
	}
};

int main()
{
	Student stu1("양관식", 20);
	Student stu2("오애순", 25);

	stu2 = stu1;

	stu1.ShowData();
	stu2.ShowData();

	return 0;
}
*/