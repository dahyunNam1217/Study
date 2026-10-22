/*
1)  STL 

표준 C++ 라이브러리  (Standard Template Library)
프로그램에 필요한 자료구조와 알고리즘을 template 로 제공하는 라이브러리.

2) STL 의 구성요소.

Container
 - 객체를 저장하는 객체. 자료구조, 클래스 템플릿으로 구현되어 있습니다.

	sequence container 종류    (순서) : array, vector, list, deque
	associative container 종류 (연관) : set, multiset, map, multimap

Iterator (반복자)
 - 포인터와 같은 개념으로 컨체이너의 원소를 가리키고, 가리키는 원소에 접근하여 다음 원소를 가리키는 기능. 순회.

Algorithm
 - 정렬, 삭제, 검색, 연산 등을 해결하는 일반적인 방법을 제공하는 함수 템플릿.

Function Object
 - 함수처럼 동작하는 객체, operator() 연산자를 오버로딩한 객체.
 - 컨테이너와 알고리즘 등에 클라이언트 정책을 반영하게 한다.

Container Adeptor
 - 구성요소의 인터페이스를 변경해 새로운 인터페이스를 갖는 구성요소로 변경.

  stack, queue, priority_queue : Container Adeptor를 이용해서 변경.

Allocator
 - 컨테이너의 메모리의 할당 정책, 캡슐화한 클래스 객체.

*/




