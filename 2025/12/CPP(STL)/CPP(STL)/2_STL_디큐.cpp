/*
deque Container

deque 는 vector 의 단점을 보완하기 위해서 만들어진 Container 입니다.

배열 기반의 구조.

Vector의 단점 ?
새로운 윈소가 추가될때마다 메모리를 재 할당후 이전 원소를 복사하는 방식.
삽입시에 성능이 저하.

deque는 이러한 단점을 보완하기 위해서 여러개의 메모리 블록을 할당하고
하나의 블록처럼 여기는 기능을 제공한다.

--> deque는 메모리가 부족할때마다 일정한 크기의 새로운 메모리 블록을 할당하고
이전 원소를 복사하지 않음.

--> 데이터의 삽입과 삭제가 front 와 back 에서 이루어진다.

===========================================================================
*/

/*
// deque의 사용 (임의로 int 사용)
#include <deque> // 헤더 파일을 추가

// deque 선언
deque<[data type]>[변수 이름];

ex > deque<int> dq;


// 생성자와 연산자

deque<int> dq;
-비어있는 deque를 생성.

deque<int> dq(5);
-기본값이(0)으로 초기화된, 5개의 원소를 가진 dq를 생성.

deque<int> dq(5, 2);
-기본값이(2)으로 초기화된, 5개의 원소를 가진 dq를 생성.

deque<int> dq2(dq1);
-qd2는 qd1을 복사해서 생성됩니다.

// 비교 가능
deque<int> dq1;
deque<int> qd2;
-연산자로 대소 비교 가능. "==", "!=", ">", "<", ">=", "<="
*/

/*
// deque의 멤버 함수 (거의 모든 STL과 비슷..??)

// deque 에는 capacity 멤버 함수가 없읍니다. !!!

#include <iostream>
#include <deque>
using namespace std;

int main()
{
	int idx = 0;		// sample

	deque<int> dq;		//	기본

	dq.assign(5, 2);	//	2의 값으로 5개의 원소 할당.

	dq.at(idx);			//	idx 번째 원소를 참조합니다. 범위 점검이 된다!! (idx) = 7, 범위를 벗어남을 점검해준다. 안전하다.

	dq[idx];			//	idx 번째 원소를 참조합니다. dq.at(idx) 보다 속도가 빠름! 범위 점검이 안된다!! = 배열

	dq.front();			//	첫번째 원소를 참조합니다.

	dq.back();			//	마지막 원소를 참조합니다.

	dq.clear();			//	모든 원소를 제거합니다.
						

	dq.push_front(3);	//	첫번째 원소 앞에 원소 3을 삽입합니다.

	dq.pop_front();		//	첫번째 원소를 제거합니다.

	dq.push_back(7);	//	마지막 원소 뒤에 원소 7을 삽입합니다.

	dq.pop_back();		//	마지막 원소를 제거한다.


	dq.begin();			//	첫번째 원소를 가리킵니다. (iterator 와 사용)

	dq.end();			//	마지막 "다음"을 가리킵니다. (iterator 와 사용)

	dq.rbegin();			//	reverse begin (꺼꾸로 해서 첫번째의 원소를 가리킨다). (iterator 와 사용)

	dq.rend();			//	reverse end   (꺼꾸로 해서 마지막의 다음을 가리킨다). (iterator 와 사용)


	dq.resize(n);		//	크기를 n으로 변경한다. 커진 경우에는 default 값인 0으로 초기화 한다.

	dq.resize(n, 3);	//	크기를 n으로 변경한다. 커진 경우에는 3으로 초기화 한다.

	dq.size();			//	원소의 갯수를 리턴한다.


	deque<int> dq1;		//	설명을 위한..
	deque<int> dq2;		//	생성..

	dq2.swap(dq1);		//	dq1 과 dq2의 원소를 바꿔줍니다.


	dq.insert(2, 3, 4);	//	2번째 위치에 3개의 4값을 삽입합니다.(뒤셋놈들은 뒤로 밀림)

	dq.insert(2, 3);	//	2번째 위치에 3의 값을 입력 합니다.
						//	삽입한 곳의 iterator를 반환 합니다.

	dq.erase(iter);		//	iter 가 가리키는 원소를 제거합니다.

	dq.empty();			//	deque가 비었으면 리턴 true.
						//	비어있다의 기준은 size가 0이라는 것이지, capacity와는 상관이 없음.

	return 0;
}
*/

/*
///////////////////////////////////////////
// 앞뒤 삽입, 역으로 출력


#include <iostream>
#include <deque>
using namespace std;

int main()
{
	deque<int> dq;

	// 데이터 입력 : 10,20,30,40,50
	for (int i = 0; i < 10; i++)
	{
		dq.push_back((i + 1) * 10);
	}

	// iterator 선언
	deque<int>::iterator iter;

	// 데이터 확인.
	for (iter = dq.begin(); iter != dq.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 앞뒤 삽입.
	dq.push_front(2);
	dq.push_front(1);
	dq.push_back(200);
	dq.push_back(300);

	// 데이터 확인.
	for (iter = dq.begin(); iter != dq.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 역순으로 출력?!!
	deque<int>::reverse_iterator rIter;
	
	// 데이터 확인.
	for (rIter = dq.rbegin(); rIter != dq.rend(); rIter++)
	{
		cout << *rIter << " / ";
	}
	cout << endl << endl;


	return 0;
}
*/