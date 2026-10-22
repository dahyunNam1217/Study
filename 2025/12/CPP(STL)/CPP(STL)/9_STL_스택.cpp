/*
// Stack Container

LIFO 방식 (Last In First Out) 방식

adapter 방식 : vector, deque, list container 에 붙여서 (기반으로) 사용이 가능합니다. ???

내부적으로 vector, deque, list 구조로 구현이 되어있으나
Stack 이라는 포장지로 잘 감싸서 
stack 과 같이 작동하도록 멤버함수등을 지원해 주는것!!!

default 는 deque container 기반으로 작동합니다.

// 사용법

<stack> 헤더 파일을 사용.

// 생성 방법

ex1) stack<int> st;
ex2) stack<sting> st;

// 내부 컨테이너 구조를 바꾸는 형식
stack< [Data type], [Container Type] > [변수 이름];

ex3) stack< int, list<int> > st;
ex3) stack< string, vector<string> > st;

// 연산자 사용 가능 ( ==, !=, <, >, <=, >= )
*/

/*
//--------------------------------------------
// 멤버 함수

#include <stack>
using namespace std;

int main()
{
	stack<int> st;

	st.empty();		//	비어있는지 확인

	st.size();		//	사이즈 반환

	st.top();		//	맨 위에 있는 인자 반환.

	st.push(999);	//	데이터 삽입(value)

	st.pop();		//	top이 가리키는 원소를 삭제.

	return 0;
}
*/

/*
//--------------------------------------------
// Stack 예제

#include <iostream>
#include <stack>
using namespace std;

int main()
{
	stack<int> st;

	st.push(10);
	st.push(20);
	st.push(30);
	st.push(40);
	st.push(50);

	// 출력
	cout << "st.size() : " << st.size() << endl;

	// 인자
	cout << "st.top() -> st.pop() " << endl;
	while (!st.empty())
	{
		cout << st.top() << endl;
		st.pop();
	}

	return 0;
}
*/


/*
//--------------------------------------------
// Stack 예제 2
// 간단한 괄호 검사 (오류 검사)   =  ()  {}  []


#include <iostream>
#include <stack>
using namespace std;

// 에러 처리
void Error()
{
	cout << "=> Wrong !!" << endl;
}

int main()
{
	stack<char> st;

	// 기본 6개의 값만 입력 받도록 합니다.
	// 괄호의 우선 순위는 고려 안함.

	char c;

	for (int i = 0; i < 6; i++)
	{
		cin >> c;

		// 초기 입력이 닫힘인경우!! ?  ), } , ]
		if (c == ')' || c == '}' || c == ']')
		{
			// 처음인데 닫는 괄호가 오는 경우. ==> 오류
			if (st.empty())
			{
				//에러 처리
				Error();
				return -1;
			}

			// 짝이 맞는지 확인.
			if (
				(c == ')' && st.top() == '(') ||
				(c == '}' && st.top() == '{') ||
				(c == ']' && st.top() == '[')
				)
			{
				st.pop();		//	맞으면 pop
				continue;
			}
		}

		st.push(c);
	}

	// 다 끝났는데 남아있는 경우!!
	if (!st.empty())
	{
		Error();
		return -1;
	}

	// 짝이 다 맞음!!
	cout << "=> Corrent!!" << endl;

	return 0;
}
*/