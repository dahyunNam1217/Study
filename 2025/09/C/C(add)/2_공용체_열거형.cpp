
// 공용체 (union)
/*
#include <stdio.h>

union intbox
{
	int a;
	int b;
};

int main()
{
	union intbox uA;

	uA.a = 10;
	uA.b = 20;
	return 0;
}
*/

/*
#include <stdio.h>

union readbuff
{
	unsigned int a;		//	4바이트
	unsigned short b;	//	2바이트
	unsigned char c;	//	1바이트
};

int main()
{
	union readbuff var;

	//var.a = 0xffffffff;
	var.a = 0x12345678;

	printf(" %x\n", var.a);
	printf(" %x\n", var.b);
	printf(" %x\n", var.c);

	return 0;
}
*/


//-----------------------------------------------
// 열거형 (enum) = enumerated Types  장점 : 가독성이 높아 진다. 변수의 값에 의미 부여 가능.

/*
enum 열거형 이름
{
	열거 멤버;
};
*/

/*
#include <stdio.h>

animation anim[20];  // 동작.

anim[0];		// 대기, idle
anim[1];		// 공격, attack
anim[2];		// 죽음, die

// 대기상태 적용
character = anim[0];
// 공격 상태
character = anim[1];
// 죽음 상태
character = anim[2];  // ?? 일일히 알고있어야 함.

// enum 사용..
enum
{
	idle,		//  = 0
	attack,		//	= 1
	die			//	= 2
};

character = anim[idle];
character = anim[attack];
character = anim[die];

*/

/*
#include <stdio.h>

int main()
{
	enum Days {
		Sunday = 0,		//	= 0
		Monday,			//	= 1
		Tuesday,		//	= 2
		Wednesday,
		Thursday,
		Friday,
		Saturday		//	= 6
	};

	Days Theday;
	int j = 0;

	printf("요일을 입력하세요. (0과 6사이)\n");
	scanf_s("%d", &j);
	Theday = Days(j);

	//if(Theday == 0 || Theday == 6)
	if (Theday == Sunday || Theday == Saturday)		//	일요일 또는 토요일 (휴일인지 확인)
	{
		printf(" 주말 입니다. \n");
	}
	else
	{
		printf(" 평일 입니다. \n");
	}

	return 0;
}
*/