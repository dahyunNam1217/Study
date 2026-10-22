#pragma once	// include 를 해도 한번만 읽어라.

// 헤더 파일에 정의.

// - 전역 변수
// - 구조체, 공용체, 열거체, 클래스
// - 함수의 원형
// - 일부 특정한 함수 (인라인 함수)
// - 매크로

#include <iostream>

using namespace std;

class CBook
{
private:
	char* title;
	char* author;
	int price;
public:
	void move(int num) {};
	void name();	// 선언!!

	CBook();			// 생성자!!! (constructor)
	CBook(int reset);	// 생성자!!! (constructor)
	~CBook();			// 소멸자! (destructor)

	// 1. 초기화 함수.
	void setPrice(int _price) { price = _price; }

	// 2. 클래스 사용 함수.
	void PricePrint() { cout << "가격은 " << price << "원 입니다." << endl; }
};

