/*
// namespace

//namespace 이름
//{
//	// 변수, 함수....
//}

// 예 > 작업 팀 이름 설정

#include <iostream>

// A팀, B팀 이 존재.

// A
void nameChange()
{
	std::cout << "A팀의 함수 호출" << std::endl;
}

void nameChange2()
{
	nameChange();
	nameChange();
	nameChange();
}

// B
void nameChange()
{
	std::cout << "B팀의 함수 호출" << std::endl;
}

int main()
{
	nameChange();			// 함수 이름이 중복됨!!  에러?

	return 0;
}
*/

/*
//------------------------------------
//  협의!!!

#include <iostream>

// A팀, B팀 이 존재.

// A
namespace A
{
	void nameChange()
	{
		std::cout << "A팀의 함수 호출" << std::endl;
	}

	void nameChange2()
	{
		nameChange();
		nameChange();
		nameChange();
	}
}

// B
namespace B
{
	void nameChange()
	{
		std::cout << "B팀의 함수 호출" << std::endl;
	}
}

int main()
{
	A::nameChange();

	B::nameChange();

	A::nameChange2();

	return 0;
}
*/

//-------------------------------------------------
/*
//  using   (네임스페이스 귀찮은 프로그래머들을 위해..-_-a)

#include <iostream>

// A팀, B팀 이 존재.

using namespace std;

// A
namespace A
{
	void nameChange()
	{
		//std::cout << "A팀의 함수 호출" << std::endl;
		cout << "A팀의 함수 호출" << endl;
	}

	void nameChange2()
	{
		nameChange();
		nameChange();
		nameChange();
	}
}

// B
namespace B
{
	void nameChange()
	{
		//std::cout << "B팀의 함수 호출" << std::endl;
		cout << "B팀의 함수 호출" << endl;
	}
}

using namespace A;  // -_-a   namespace 없애줌..


int main()
{
	nameChange();

	B::nameChange();

	nameChange2();
	nameChange2();
	nameChange2();
	nameChange();

	nameChange2();

	return 0;
}
*/

/*
// 사용 제약 가능.
#include <iostream>

// A팀, B팀 이 존재.

using namespace std;

// A
namespace A
{
	void nameChange()
	{
		//std::cout << "A팀의 함수 호출" << std::endl;
		cout << "A팀의 함수 호출" << endl;
	}

	void nameChange2()   // 자주 사용하는것만 처리.
	{
		nameChange();
		nameChange();
		nameChange();
	}
		
	void nameChange3()
	{
	}
}

using A::nameChange2;		// 얘만 편애!!

int main()
{
	A::nameChange();
	A::nameChange2();
	A::nameChange3();

	nameChange2();

	return 0;
}
*/