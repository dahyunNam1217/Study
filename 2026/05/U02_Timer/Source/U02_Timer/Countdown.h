// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
//#include <Components/TextRenderComponent.h>
//#include "Runtime/Engine/classes/Components/TextRenderComponent.h"

#include "Countdown.generated.h"

UCLASS()
class U02_TIMER_API ACountdown : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACountdown();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	//// Called every frame
	//virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere)
	int32 CountdownTime;

	UTextRenderComponent* CountdownText;

public:
	// 화면 글자 출력
	void UpdateTimerDisplay();

	// 타이머 관련
	void AdvencedTimer();

	// 타이머 종료시 실행.
	//UFUNCTION()
	//void CountdownHasFinished();

	// 타이머 종료시 실행.(선행작업)
	UFUNCTION(BlueprintNativeEvent)
	void CountdownHasFinished();
	virtual void CountdownHasFinished_Implementation();


	FTimerHandle CountdownTimerHandle;

};
