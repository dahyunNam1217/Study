/*
// Queue Container

FIFO 방식 (First In First Out) 방식으로 동작 합니다.

adapter 방식 : deque, list container 에 붙여서 (기반으로) 사용이 가능합니다. ???

내부적으로 deque, list 구조로 구현이 되어있음

queue와 같이 작동하도록 멤버함수등을 지원해 주는것!!!

default 는 deque container 기반으로 작동합니다.

// 사용법

<queue> 헤더 파일을 사용.

// 생성 방법

ex1) queue<int> q;
ex2) queue<sting> q;

// 내부 컨테이너 구조를 바꾸는 형식

ex3) queue< int, list<int> > q;
ex3) queue< string, list<string> > q;

// 연산자 사용 가능 ( ==, !=, <, >, <=, >= )
*/

/*
//--------------------------------------------
// 멤버 함수

#include <queue>
using namespace std;

int main()
{
	queue<int> q;

	q.front();		//	첫번째 원소에 접근합니다. 들어간지 가장 오래된 원소.

	q.back();		//	마지막 원소에 접근합니다. 가장 최근에 들어간 원소.

	q.empty();		//	비어있으면 true, size()가 0이면 true;

	q.size();		//	원소의 갯수를 반환합니다.

	q.push(999);	//	맨 뒤에 원소를 집어 넣는다.

	q.pop();		//	맨 앞에 있는 원소를 삭제한다.

	return 0;
}
*/


//--------------------------------------------
// 멤버 함수

#include <iostream>
#include <queue>
using namespace std;

int main()
{
	queue<int> q;

	cout << "size  : " << q.size() << endl;
	cout << "empty : " << q.empty() << endl;
	cout << "==================================" << endl;

	q.push(10);
	q.push(20);
	q.push(30);
	q.push(40);
	q.push(50);
	q.push(60);

	cout << "size  : " << q.size() << endl;
	cout << "empty : " << q.empty() << endl;
	cout << "front : " << q.front() << endl;
	cout << "back  : " << q.back() << endl;
	cout << "==================================" << endl;

	while (!q.empty())
	{
		cout << q.front() << endl;
		q.pop();
	}
	cout << "==================================" << endl;

	cout << "size  : " << q.size() << endl;
	cout << "empty : " << q.empty() << endl;	
	cout << "==================================" << endl;

	return 0;
}