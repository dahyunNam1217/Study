/*
// List Container

C++ 의 List 는 더블 링크드 리스트(Double Linked List)와 구조가 같다.

노드 기반 컨테이너

장점 : 정렬, 합치기, 이어 붙이기(sort, merge, splice)

단점 : 임의 접근 반복자 사용 불가능. (at(), [])

대신 탐색에는 양방향 반복자 사용(++, --)

push_front(); pop_front(); push_back(); pop_back();  LIST 양끝에서.. 사용 가능!!

insert(), erase() 멤버 함수를 통해서 노드 중간에 삽입 & 삭제가 용이하다!! (좋다!!)
*/

/*
// ==========================================================================
// list의 사용 (임의로 int 사용)
#include <list> // 헤더 파일을 추가

// list 선언
list<[data type]>[변수 이름];

ex  > list<int> lt1;
ex2 > list<string> lt2;

// 생성자와 연산자

list<int> lt;
-비어있는 list를 생성.

list<int> lt(5);
-기본값이(0)으로 초기화된, 5개의 원소를 가진 lt를 생성.

list<int> lt1(5, 2);
-기본값이(2)으로 초기화된, 5개의 원소를 가진 lt를 생성.

list<int> lt2(lt1);
-lt2는 lt1을 복사해서 생성됩니다.

// 비교 가능
list<int> lt1;
list<int> lt2;
-연산자로 대소 비교 가능. "==", "!=", ">", "<", ">=", "<="
*/

/*
// ==========================================================================
// list의 멤버 함수 (거의 모든 STL과 비슷..??)

#include <iostream>
#include <list>
using namespace std;

int main()
{
	int idx = 0, k = 0;	// sample

	list<int> lt;		//	기본

	list<int>::iterator iter;

	lt.assign(5, 2);	//	2의 값으로 5개의 원소 할당.


	lt.front();			//	첫번째 원소를 참조합니다.

	lt.back();			//	마지막 원소를 참조합니다.

	lt.clear();			//	모든 원소를 제거합니다.


	lt.push_front(3);	//	첫번째 원소 앞에 원소 3을 삽입합니다.

	lt.pop_front();		//	첫번째 원소를 제거합니다.

	lt.push_back(7);	//	마지막 원소 뒤에 원소 7을 삽입합니다.

	lt.pop_back();		//	마지막 원소를 제거한다.


	lt.begin();			//	첫번째 원소를 가리킵니다. (iterator 와 사용)

	lt.end();			//	마지막 "다음"을 가리킵니다. (iterator 와 사용)

	lt.rbegin();		//	reverse begin (꺼꾸로 해서 첫번째의 원소를 가리킨다). (iterator 와 사용)

	lt.rend();			//	reverse end   (꺼꾸로 해서 마지막의 다음을 가리킨다). (iterator 와 사용)


	lt.insert(iter, k);	//	iter가 가리키는 위치에 원소 k의 값을 삽입 합니다.
						//	삽입한 곳의 iterator를 반환 합니다.

	lt.erase(iter);		//	iter 가 가리키는 원소를 제거합니다.
						//	삭제한 원소를 가리키는 iterator를 반환합니다.

	lt.remove(k);		//	k 와 같은 원소를 모두 제거합니다.(편함!!)

	lt.remove_if(predicate);	//	단항 조건자 Predicate에 해당하는 원소를 모두 제거합니다.(더 편함!!)

	lt.reverse();		//	원소들의 순차열을 뒤집습니다.

	lt.sort();			//	모든 원소를 디폴트(오름차순)으로 정렬합니다.
						//	파라미터 이항 조건자가 올수 있습니다. 정렬기준을 바꿀수 있다.(내림차순)


	list<int> lt1;		//	설명을 위한..
	list<int> lt2;		//	생성..
	list<int>::iterator iter2;

	lt2.swap(lt1);		//	lt1 과 lt2의 원소를 바꿔줍니다.

	lt2.splice(iter2, lt1);						//	lt2에서 iter2가 가리키는 곳에 lt1의 모든 원소를 잘라 붙입니다.
	lt2.splice(iter2, lt1, iter);				//	lt2에서 iter2가 가리키는 곳에 lt1의 iter가 가리키는 원소를 잘라 붙입니다.
	lt2.splice(iter2, lt1, iter1_1, iter1_2);	// (범위 처리)
												//	lt2에서 iter2가 가리키는 곳에 lt1의 (iter1_1에서 iter1_2)까지의 원소를 잘라 붙입니다.

	lt.unique();		//	인접한(양옆의) 원소가 같으면 유일하게 만듭니다. (하나만 빼고 삭제)

	lt2.merge(lt1);		//	lt1을 lt2 내부로 합병 & 정렬 합니다. 기준은 오름차순(디폴트)
						//	두 번째 파라미터 이항 조건자가 올 수 있습니다. 정렬기준을 바꿀수 있다.(내림차순)

	lt.size();			//	원소의 갯수를 리턴한다.


	// list 에만 존재하는 remove, remove_if, sort, splice, unique, merge !!!!

	return 0;
}
*/

/*
// remove & remove_if

#include <iostream>
#include <list>
using namespace std;

// 조건 체크 함수 : 100과 200사이면 true를 리턴.
bool predicate(int num)
{
	return num >= 100 && num <= 200;
}

int main()
{
	list<int> lt;

	lt.push_back(10);
	lt.push_back(20);
	lt.push_back(108);
	lt.push_back(60);
	lt.push_back(10);
	lt.push_back(100);
	lt.push_back(40);
	lt.push_back(50);
	lt.push_back(10);
	lt.push_back(109);
	lt.push_back(30);
	lt.push_back(220);
	lt.push_back(10);

	list<int>::iterator iter;

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// remove : 원소가 10인 것 제거
	lt.remove(10);

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 조건 지우기 : predicate 함수가 참이면 remove 된다.
	// 100 ~ 200 사이의 원소.
	lt.remove_if(predicate);

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	return 0;
}
*/

/*
// unique, sort
#include <iostream>
#include <list>
#include <string>
using namespace std;

int main()
{
	list<string> lt;

	lt.push_back("b");
	lt.push_back("c");
	lt.push_back("a");
	lt.push_back("q");
	lt.push_back("a");
	lt.push_back("a");
	lt.push_back("k");
	lt.push_back("j");
	lt.push_back("p");
	lt.push_back("q");
	lt.push_back("o");
	lt.push_back("e");
	lt.push_back("a");
	lt.push_back("a");

	list<string>::iterator iter;

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// unique 멤버 함수를 통해 붙어있는 인자 삭제.
	lt.unique();

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// sort 함수는 기본 오름차순, string은 알파벳순
	lt.sort();

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// sort 내림차순
	lt.sort(greater<string>());

	// 데이터 확인.
	for (iter = lt.begin(); iter != lt.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	return 0;
}
*/

/*
// splice

#include <iostream>
#include <list>
#include <string>
using namespace std;

int main()
{
	list<string> lt1;

	lt1.push_back("a");
	lt1.push_back("b");
	lt1.push_back("c");
	lt1.push_back("d");
	lt1.push_back("e");

	list<string> lt2;

	lt2.push_back("X");
	lt2.push_back("Y");
	lt2.push_back("Z");

	list<string>::iterator iter;

	// 데이터 확인.(lt)
	cout << " [lt1] : ";
	for (iter = lt1.begin(); iter != lt1.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 데이터 확인.(lt2)
	cout << " [lt2] : ";
	for (iter = lt2.begin(); iter != lt2.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	//--------------------------------------------
	iter = lt2.begin();
	iter++;

	// lt2의 iter 부분무터 lt1을 잘라서 붙인다.
	lt2.splice(iter, lt1);

	// 데이터 확인.(lt)
	cout << " [lt1] : ";
	for (iter = lt1.begin(); iter != lt1.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 데이터 확인.(lt2)
	cout << " [lt2] : ";
	for (iter = lt2.begin(); iter != lt2.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;



	return 0;
}
*/

/*
// merge

#include <iostream>
#include <list>
#include <string>
using namespace std;

int main()
{
	list<int> lt1;

	lt1.push_back(100);
	lt1.push_back(200);
	lt1.push_back(300);
	lt1.push_back(400);
	lt1.push_back(500);

	list<int> lt2;

	lt2.push_back(111);
	lt2.push_back(444);
	lt2.push_back(555);

	list<int>::iterator iter;

	// 데이터 확인.(lt)
	cout << " [lt1] : ";
	for (iter = lt1.begin(); iter != lt1.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 데이터 확인.(lt2)
	cout << " [lt2] : ";
	for (iter = lt2.begin(); iter != lt2.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	//--------------------------------------------

	// merge (sort까지 한번에..) 
	// -> 주의!! merge 함수가 데개로 동작하기 위해서는 list인 lt1,lt2가 이미 정렬이 되어있어야함.
	lt2.merge(lt1);

	// 데이터 확인.(lt)
	cout << " [lt1] : ";
	for (iter = lt1.begin(); iter != lt1.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;

	// 데이터 확인.(lt2)
	cout << " [lt2] : ";
	for (iter = lt2.begin(); iter != lt2.end(); iter++)
	{
		cout << *iter << " / ";
	}
	cout << endl << endl;


	return 0;
}
*/