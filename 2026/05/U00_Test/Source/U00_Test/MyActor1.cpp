// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor1.h"

// Sets default values
AMyActor1::AMyActor1()
{
 	//// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	//PrimaryActorTick.bCanEverTick = true;

	UE_LOG(LogTemp, Log, TEXT("Constructor"));
	//UE_LOG(LogTemp, Error, TEXT("Error Message"));			//	빨간색
	//UE_LOG(LogTemp, Warning, TEXT("Warning Message"));		//	노란색
	//UE_LOG(LogTemp, Display, TEXT("Display Message"));		//	하얀색
	//UE_LOG(LogTemp, Fatal, TEXT("Fatal Message"));			//	(언리얼엔진)프로그램 중지!!! -> 크래쉬 리포트 발생!!!

	// 초기화
	TotalDamage = 200;
	DamageTimeInSecond = 1.0f;
	CharacterName = TEXT("TEST");
	bAttackable = true;
}

// Called when the game starts or when spawned
void AMyActor1::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("BeginPlay()"));


	CallFromCpp();	
}

void AMyActor1::FunctionName()
{
	// 동작 + 행동...
}

void AMyActor1::CalculateDPS()
{
	// 계산
	DamagePerSecond = TotalDamage / DamageTimeInSecond;
}

void AMyActor1::CallFromCpp_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("AMyActor1::CallFromCpp_Implementation()"));

	str.Append(TEXT("__Implementation"));
}

void AMyActor1::PostInitProperties()
{
	Super::PostInitProperties();
	CalculateDPS();
}

void AMyActor1::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	CalculateDPS();
	Super::PostEditChangeProperty(PropertyChangedEvent);
}

//// Called every frame
//void AMyActor1::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//	UE_LOG(LogTemp, Log, TEXT("Tick"));
//
//}

