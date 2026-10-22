
// 템플릿 (template) = 주형. 플. 형틀???

// 일정한 틀이나 형식을 제공해서 반복적인 작업을 효율적으로 처리하기 위해 만든것을 의미.

// 어떤 특정한 모양을 만들기 위해 만들어진 틀.


// 국화 모양 틀 :  빵반죽재료 -> 국화빵, 초컬릿 -> 국화모양초컬릿, 플라스틱 -> 국화모양장난감.

// 함수 템플릿 (Function Template)
// 클래스 템플릿 (Class Template)

/*
//------------------------------------------
// 함수 템플릿 (Function Template)

#include <iostream>
using namespace std;

void Swap(int& num1, int& num2)
{
	int temp = num1;
	num1 = num2;
	num2 = temp;
}

void Swap(float& num1, float& num2)
{
	float temp = num1;
	num1 = num2;
	num2 = temp;
}

int main()
{
	int num1 = 10;
	int num2 = 20;

	// 확인
	cout << "num1 : " << num1 << " , num2 : " << num2 << endl;

	// 교환
	Swap(num1, num2);

	// 확인
	cout << "num1 : " << num1 << " , num2 : " << num2 << endl;

	float num3 = 10.25f;
	float num4 = 20.45f;

	// 확인
	cout << "num3 : " << num3 << " , num4 : " << num4 << endl;

	// 교환
	Swap(num3, num4);

	// 확인
	cout << "num3 : " << num3 << " , num4 : " << num4 << endl;

	return 0;
}
*/


/*
#include <iostream>
using namespace std;

template <class T>		// template <typename T> 같은 거임!!
void Swap(T& num1, T& num2)
{
	T temp = num1;
	num1 = num2;
	num2 = temp;
}

//void Swap(float& num1, float& num2)
//{
//	float temp = num1;
//	num1 = num2;
//	num2 = temp;
//}
//
//void Swap(double& num1, double& num2)
//{
//	double temp = num1;
//	num1 = num2;
//	num2 = temp;
//}

int main()
{
	int num1 = 10;
	int num2 = 20;

	// 확인
	cout << "num1 : " << num1 << " , num2 : " << num2 << endl;

	// 교환
	Swap(num1, num2);

	// 확인
	cout << "num1 : " << num1 << " , num2 : " << num2 << endl;

	float num3 = 10.25f;
	float num4 = 20.45f;

	// 확인
	cout << "num3 : " << num3 << " , num4 : " << num4 << endl;

	// 교환
	Swap(num3, num4);

	// 확인
	cout << "num3 : " << num3 << " , num4 : " << num4 << endl;

	string str5 = "해원";
	string str6 = "엔믹스";

	// 확인
	cout << "str5 : " << str5 << " , str6 : " << str6 << endl;

	// 교환
	Swap(str5, str6);

	// 확인
	cout << "str5 : " << str5 << " , str6 : " << str6 << endl;


	return 0;
}

// 결과
num1: 10, num2 : 20
num1 : 20, num2 : 10
num3 : 10.25, num4 : 20.45
num3 : 20.45, num4 : 10.25
str5 : 해원, str6 : 엔믹스
str5 : 엔믹스, str6 : 해원
*/

/*
//------------------------------------------
// 클래스 템플릿 (Class Template)

//template <typename 타입이름>
//class 클래스템플릿이름
//{
//	// 클래스 멤버 선언.
//};


#include <iostream>
using namespace std;

template <typename T>
class Data
{
private:
	T data;
public:
	Data(T dt);
	T getData();	
};

int main()
{
	Data<string> strData("템플릿클래스");

	Data<int> intData(1004);

	cout << "strData : " << strData.getData() << endl;

	cout << "intData : " << intData.getData() << endl;

	return 0;
}

template<typename T>
Data<T>::Data(T dt)
{
	data = dt;
}

template<typename T>
T Data<T>::getData()
{
	return data;
}

// 결과
strData: 템플릿클래스
intData : 1004


//------------------------------------------
// 클래스 템플릿의 특징

1. 하나 이상의 템플릿 인수를 가지는 클래스 템플릿 선언 가능.

template <typename T, int i>	 // 두개의 템플릿 인수를 가지는 클래스 템플릿.
class Data
{
	//...
};

2. 클래스 템플릿에 디폴트 템플릿 인수를 명시할수 있다.

template <typename T = int, int i>	 // 디폴트 템플릿 인수의 타입을 int형으로 명시.
class Data
{
	//...
};

3.클래스 템플릿을 기초 클래소로 하여 상속할 수 있다.

template <typename Type>
class DataY : public DataX <type>	// 클래스 템플릿 DataX를 상속 받음.
{
	//...
};
*/