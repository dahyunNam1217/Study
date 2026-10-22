
// 템플릿 (template)

// 틀, 주형,  국화모양 틀.      빵 반죽 => 국화빵,   초컬릿 => 국화모양초컬릿

/*
//  함수 템플릿 -> 함수를 찍어내는 틀.   (예: 교환함수)

#include <iostream>
using namespace std;

void Swap(int& num1, int& num2)
{
	int temp = num1;
	num1 = num2;
	num2 = temp;
}

void Swap2(double& num1, double& num2)
{
	double temp = num1;
	num1 = num2;
	num2 = temp;
}


int main()
{
	// 정수 교환
	int num1 = 10, num2 = 40;

	cout << " Before : num1:" << num1 << " , num2 : " << num2 << endl;
	Swap(num1, num2);
	cout << " After  : num1:" << num1 << " , num2 : " << num2 << endl;

	// 실수 교환
	double num3 = 10.1f, num4 = 40.4f;

	cout << " Before : num3:" << num3 << " , num4 : " << num4 << endl;
	Swap2(num3, num4);
	cout << " After  : num3:" << num3 << " , num4 : " << num4 << endl;


	return 0;
}
*/

//-------------------------------------------------------------------
/*
#include <iostream>
using namespace std;

//template <class T>	//	같은거임.
template <typename T>
void Swap(T& num1, T& num2)
{
	T temp = num1;
	num1 = num2;
	num2 = temp;
}

int main()
{
	// 정수 교환
	int num1 = 10, num2 = 40;

	cout << " Before : num1:" << num1 << " , num2 : " << num2 << endl;

	Swap(num1, num2);
	
	cout << " After  : num1:" << num1 << " , num2 : " << num2 << endl;

	// 실수 교환
	double num3 = 10.1f, num4 = 40.4f;

	cout << " Before : num3:" << num3 << " , num4 : " << num4 << endl;
	Swap(num3, num4);
	cout << " After  : num3:" << num3 << " , num4 : " << num4 << endl;

	return 0;
}
*/

//------------------------------------------------------------
//  클래스 템플릿 -> 클래스를 찍어내는 틀.  (Class Template)
/*

#include <iostream>
using namespace std;

template <typename T>
class Data {
private:
	T data;
public:
	Data(T data) : data(data) {}

	void ShowInfo() { cout << data << endl; }
};

int main()
{
	Data<int> data1(50);
	data1.ShowInfo();

	Data<char> data2('A');
	data2.ShowInfo();

	Data<double> data3(24.377);
	data3.ShowInfo();

	return 0;
}
*/