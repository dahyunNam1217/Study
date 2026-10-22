// Fill out your copyright notice in the Description page of Project Settings.


#include "Countdown.h"

// Sets default values
ACountdown::ACountdown()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	//PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bCanEverTick = false;

	CountdownText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("CountdownText"));
	CountdownText->SetHorizontalAlignment(EHTA_Center);
	CountdownText->SetWorldSize(150.0f);
	CountdownText->SetupAttachment(RootComponent);
	//RootComponent = CountdownText;
	CountdownTime = 3;
}

// Called when the game starts or when spawned
void ACountdown::BeginPlay()
{
	Super::BeginPlay();

	UpdateTimerDisplay();
	
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ACountdown::AdvencedTimer, 1.0f, true);
}

//// Called every frame
//void ACountdown::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}

void ACountdown::UpdateTimerDisplay()
{
	//CountdownText->SetText(FString::FromInt(FMath::Max(CountdownTime, 0)));
	CountdownText->SetText(FText::AsNumber(FMath::Max(CountdownTime, 0)));
}

void ACountdown::AdvencedTimer()
{
	--CountdownTime;
	UpdateTimerDisplay();

	if (CountdownTime < 1)
	{
		// 타이머가 끝났으므로 타이머 실행을 중지한다.
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);

		CountdownHasFinished();
	}
}

//// 타이머가 종료될때 실행.
//void ACountdown::CountdownHasFinished()
//{
//	//CountdownText->SetText(TEXT("GO!!");
//	CountdownText->SetText(FText::FromString(TEXT("GO!!")));
//}

// 타이머가 종료될때 실행.
void ACountdown::CountdownHasFinished_Implementation()
{
	CountdownText->SetText(FText::FromString(TEXT("GO!!!")));
}

