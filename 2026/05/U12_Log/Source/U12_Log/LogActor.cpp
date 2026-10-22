// Fill out your copyright notice in the Description page of Project Settings.


#include "LogActor.h"
#include "U12_Log.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ALogActor::ALogActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    // https://dev.epicgames.com/documentation/unreal-engine/logging-in-unreal-engine?application_version=5.3
	
	// 7단계
	// Log			: 로그 파일 출력 O / 게임내의 콘솔 출력 X / 에디터의 출력 로그탭을 통해 계속 출력된다.
	// Warning		: 로그 파일 출력 O / 게임내의 콘솔 출력 O / 노란색으로 표시
	// Error		: 로그 파일 출력 O / 게임내의 콘솔 출력 O / 빨간색으로 표시
	// Display		: 로그 파일 출력 O / 게임내의 콘솔 출력 O / 하얀색으로 표시
	// Fatal		: 로그 파일 출력 O / 게임내의 콘솔 출력 O / 로그가 비활성화 된 경우에도 작동이 중단!!
	// Verbose		: 로그 파일 출력 O / 게임내의 콘솔 출력 X / 일반적으로 자세한 로깅 및 디버깅에 사용.
	// VeryVerbose	: 로그 파일 출력 O / 게임내의 콘솔 출력 X / 일반적으로 대량의 로그를 출력하는 상세한 로깅에 사용.

	UE_LOG(LogTemp, Log, TEXT("Log Message 1"));
	UE_LOG(LogTemp, Warning, TEXT("Log Warning Message 2"));		//	노란색
	UE_LOG(LogTemp, Error, TEXT("Log Error Message 3"));			//	빨간색	
	UE_LOG(LogTemp, Display, TEXT("Log Display Message 4"));		//	하얀색
	//UE_LOG(LogTemp, Fatal, TEXT("Log Fatal Message5"));			//	(언리얼엔진)프로그램 중지!!! -> 크래쉬 리포트 발생!!!
	UE_LOG(LogTemp, Verbose, TEXT("Log Message 6"));
	UE_LOG(LogTemp, VeryVerbose, TEXT("Log Message 7"));

	// 언리얼 Log 카테고리 (90개 정도)
	UE_LOG(LogTexture, Log, TEXT("LogTexture Message Error"));

	// 커스텀으로 내가 만든 로그!! 사용하려면 -> (프로젝트 이름).h.cpp 에 정보 추가!! -> 프로젝트 헤더 추가(프로젝트 이름.h)!!
	UE_LOG(MyLogCategory, Log, TEXT("MyLogCategory Message"));


	// Log 디버깅 -> 로그에 데이터 정보를 추가하는 법.

	// 1. 문자열 포맷팅을 이용한 로그 출력.
	FString CharacterName = TEXT("IU");
	UE_LOG(MyLogCategory, Warning, TEXT("Character Name : %s"), *CharacterName);

	// 2. 변수 로그 출력.
	int Hp = 100;
	UE_LOG(MyLogCategory, Warning, TEXT("HP : %d"), Hp);

	float AttackSpeed = 3.0f;
	UE_LOG(MyLogCategory, Warning, TEXT("AttackSpeed : %f"), AttackSpeed);

	// 3. 상태 조건 출력
	bool IsAttackable = true; // 공격가능한?
	UE_LOG(MyLogCategory, Warning, TEXT("IsAttackable : %s"), IsAttackable ? TEXT("TRUE") : TEXT("FALSE"));

	//if (IsAttackable == true)	{		TEXT("TRUE");	}	else	{		TEXT("FALSE");	}

	// 4. 오브젝트 자세한 정보
	FVector CharacterPosition = GetActorLocation();
	UE_LOG(MyLogCategory, Warning, TEXT("CharacterPosition : %s"), *CharacterPosition.ToString());

	// 5. Total 한번에 출력!!!
	UE_LOG(MyLogCategory, Error, TEXT("Character Name : %s, HP : %d, AttackSpeed : %f, CharacterPosition : %s"),
		*CharacterName, Hp, AttackSpeed, *CharacterPosition.ToString());
}

// Called when the game starts or when spawned
void ALogActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALogActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 1. 플레이 화면에 로그 출력하기... (엔진)   (-1 : 이전로그 밀어내기. 1: 새 로그를 위치에 업데이트)
	//GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Test : -1"));
	GEngine->AddOnScreenDebugMessage(1, 2.0f, FColor::Red, TEXT("Test : 1"));

	// 2. 블루프린트의 PrintString 사용 (블루프린트) #include "Kismet/KismetSystemLibrary.h" 필요!!
	UKismetSystemLibrary::PrintString(GetWorld(), TEXT("LogActor"), true, true, FLinearColor::Green, 2.0f);
}

