
/*
// 상속 오버라이딩 (Inheritance Overriding) - 재정의, 덮어쓰기

// 부모 클래스에서 이미 정의된 함수를 같은 이름으로 자식 클래스에서 재정의 하는 것을 말한다.
//  (부모의 멤버 함수와 원형이 완전히 같아야 함)


#include <iostream>
using namespace std;

class A {
public:
	void over() { cout << "A클래스의 over() 함수 호출!" << endl; }
};

class B : public A {
public:
	void over() 
	{
		A::over();			//	부모클래스 함수 호출!!

		cout << "B클래스의 over() 함수 호출!" << endl; 
	}
};

int main()
{
	B b;

	b.over();

	return 0;
}
*/


// 가상 함수 (virtual Function)

// 포인터 변수 문제 -> 예시

/*
#include <iostream>
using namespace std;

class Parent {
public:
	void func()
	{
		cout << " 부모 클래스 func()" << endl;
	}
};

class Child : public Parent {
public:
	void func()
	{
		cout << " 자식 클래스 func()" << endl;
	}
};

int main()
{
	Parent P, * pP;
	Child C;

	pP = &P;
	pP->func();

	pP = &C;
	pP->func();

	return 0;
}
*/

//-----------------------------------------------
/*
#include <iostream>
using namespace std;

class Parent {
public:
	virtual void func()
	{
		cout << " 부모 클래스 func()" << endl;
	}
};

class Child : public Parent {
public:
//	virtual void func()  // 자식 클래스에서 오버라이딩 된 것은 virtual 생략 가능!! 원칙!!
	void func()
	{
		cout << " 자식 클래스 func()" << endl;
	}
};

int main()
{
	Parent P, * pP;
	Child C;

	pP = &P;
	pP->func();

	pP = &C;
	pP->func();

	return 0;
}
*/

/*
//-----------------------------------------------
// 순수 가상 함수 (Pure Virtual Function)

// 함수의 선언만 있고, 정의는 없다.  
// 자식 클래스에서 반드시!!!  재정의 해야함.(오버라이딩)

#include <iostream>
using namespace std;

// 부모 : 동물
class Parent {
public:

	virtual void func() = 0;

};  // 추상 클래스(abstract class)


// 자식 : 행동 (호흡기관 = 물고기, 사자) (소리 = 새, 개)
class Child : public Parent {
public:	
	void func()
	{
		cout << " 자식 클래스 func()" << endl;
	}
};

int main()
{
	// Parent P;   // 불가능!!
	
	Parent * pP;

	pP = new Child;

	pP->func();

	return 0;
}
*/
//------------------------------------
/*
#include <iostream>
using namespace std;

// 부모 : 동물
class Animal {
public:

	virtual void Sound() = 0;

};  // 추상 클래스(abstract class)


// 자식 : 행동 (호흡기관 = 물고기, 사자) (소리 = 새, 개)
class Fish : public Animal {
public:
	void Sound()
	{
		cout << " 뻐끔!!" << endl;
	}
};

class Lion : public Animal {
public:
	void Sound()
	{
		cout << " 어흥!!" << endl;
	}
};

int main()
{
	Animal* pA;

	pA = new Fish;

	pA->Sound();

	Animal* pB;

	pB = new Lion;

	pB->Sound();

	return 0;
}
*/

/*
//-----------------------------------------------
// 다중 상속!! (Multiple Inheritance)

// --> 가급적이면 사용하지 않음을 권장!!!

#include <iostream>
using namespace std;

class ParentOne {
public:
	void functionOne() {
		cout << " ParentOne 클래스의 functionOne() 함수 호출!1" << endl;
	}
};

class ParentTwo {
public:
	void functionTwo() {
		cout << " ParentTwo 클래스의 functionTwo() 함수 호출!1" << endl;
	}
};

class Child : public ParentOne, public ParentTwo {
public:
	void function()
	{
		functionOne();
		functionTwo();
	}
};

int main()
{
	Child child;

	child.function();

	return 0;
}
*/