/*
// Sort Algorithm

C++ STL 에서 제공하는 알고리즘 중 하나.

sort algolithm <algolithm> 헤더 파일.

sort(start, end) 를 이용하여 (start,end)의 범위에 있는 인자(element)를 오름차순(default)으로 정렬해 주는 함수.

start를 포함하고 end를 포함하지 않는 구간. (iterator를 생각하면 됩니다)

quick sort (퀵정렬)을 기반으로 함수가 구현되어 있습니다. 평군 시간 복잡도 n log n 입니다.

따로 quick sort 를 구현할 필요 없이

C++ STL에서 제공해주는 sort 함수를 이용하면 편리하게 사용(정렬)할 수 있다.


// 원형 및 사용방법

template <typename T>
void sort(T start, T end);

template <typename T>
void sort(T start, T end, Compare comp);		//	3번쨰 인자를 넣지 않으면 기본(default) 오름 차순

sort(arr, arr + n);
sort(v.begin(), v.end);
sort(v.begin(), v.end, compare);				//	사용자 정의 함수 사용.
sort(v.begin(), v.end, greater<자료형>());		//	내림 차순.
sort(v.begin(), v.end, less<자료형>());			//	오름 차순.
*/

/*
////////////////////////////////////////////////
// 배열 sort (오름차순)

#include <iostream>
#include <algorithm>
using namespace std;

void Print(int* arr)
{
	cout << "arr[i] : ";

	for (int i = 0; i < 10; i++)
	{
		cout << arr[i] << " , ";
	}
	cout << endl << endl;
}

int main()
{
	int arr[10] = { 3,7,2,4,1,0,9,8,5,6 };

	// 확인
	Print(arr);

	// 디폴트 오름차순으로 정렬
	sort(arr, arr + 10);
	
	// 확인
	Print(arr);

	return 0;
}
*/

/*
////////////////////////////////////////////////
// 백터 컨테이너 정렬 (내림차순)
#include <iostream>
#include <algorithm>
#include <vector>
#include <ctime>
using namespace std;

void Print(vector<int> &v)
{
	cout << "vector : ";

	for (int i = 0; i < 10; i++)
	{
		cout << v[i] << " , ";
	}
	cout << endl << endl;
}

int main()
{
	// 난수 생성을 위해..
	srand((int)time(NULL));

	vector<int> v;

	int n = 10;

	// 백터에 임의의 값을 삽입
	for (int i = 0; i < n; i++)
	{
		v.push_back(rand() % 10);
	}	

	// 확인
	Print(v);

	// 내림차순 정렬
	sort(v.begin(), v.end(), greater<int>());

	// 확인
	Print(v);

	return 0;
}
*/

/*
////////////////////////////////////////////////
// 비교 (Compare) 함수를 만들어서 Sort

#include <iostream>
#include <algorithm>
#include <vector>
#include <ctime>
using namespace std;

class Student {
public:
	string name;
	int age;
	Student(string name, int age) : name(name), age(age) {}
};

void Print(vector<Student>& v)
{
	cout << "Student : ";

	for (int i = 0; i < 5; i++)
	{
		cout << "[ " << v[i].name << " , " << v[i].age << " ]";
	}
	cout << endl << endl;
}

bool compare(Student a, Student b)
{
	if (a.name == b.name)			// 이름이 같으면 
	{
		return a.age < b.age;		// 나이가 작은순..
	}
	else							// 이름이 다르다면
	{
		return a.name < b.name;		// 이름 순으로..
	}
}

int main()
{
	vector<Student> v;

	v.push_back(Student("안유진", 24));
	v.push_back(Student("아이브", 10));
	v.push_back(Student("박보검", 11));
	v.push_back(Student("장원영", 8));
	v.push_back(Student("안유진", 10));		//	이놈이 예시..  이름이 같으니 나이 기준 오름차순??

	// 확인
	Print(v);

	// 정렬
	sort(v.begin(), v.end(), compare);

	// 확인
	Print(v);

	return 0;
}
*/

/*
////////////////////////////////////////////////
// 연산자 오버로딩을 이용한 Sort

#include <iostream>
#include <algorithm>
#include <vector>
#include <ctime>
using namespace std;

class Student {
public:
	string name;
	int age;
	Student(string name, int age) : name(name), age(age) {}

	bool operator<(Student s) const {		//	연산자 오버로딩!!
		// 이름이 같으면, 나이가 작은순
		if (this->name == s.name)
		{
			return this->age < s.age;
		}
		// 이름이 다르면, 이름 사전순
		else
		{
			return this->name < s.name;
		}
	}
};

void Print(vector<Student>& v)
{
	cout << "Student : ";

	for (int i = 0; i < 5; i++)
	{
		cout << "[ " << v[i].name << " , " << v[i].age << " ]";
	}
	cout << endl << endl;
}

int main()
{
	vector<Student> v;

	v.push_back(Student("안유진", 24));
	v.push_back(Student("아이브", 10));
	v.push_back(Student("박보검", 11));
	v.push_back(Student("장원영", 8));
	v.push_back(Student("안유진", 10));		//	이놈이 예시..  이름이 같으니 나이 기준 오름차순??

	// 확인
	Print(v);

	// 정렬
	sort(v.begin(), v.end());   // [begin, end) 

	// v[0] < v[1]  ==> 비교 대상 몰라?? --> 비교 오퍼레이터를 정의!!! 해결!!

	// 확인
	Print(v);

	return 0;
}
*/