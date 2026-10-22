// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CameraDirectorStruct.generated.h"

//// C++ 구조체 사용법??  --> 언리얼에서 범용적으로 사용법은 추후에..
//struct Potion // 물약
//{
//public:
//	int HP;
//	float CoolTime;
//	FString Name;
//};

USTRUCT(Atomic, BlueprintType)
struct FChangeCameraData
{
	//GENERATED_BODY()
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* Camara;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeBetweenCameraChange;	// 카메라 사이간 시간 변화.

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SmoothBlendTime;		// 블랜딩 타임.
};


UCLASS()
class U03_CAMERA_API ACameraDirectorStruct : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACameraDirectorStruct();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	// Camera Change (구조체 카메라)
	UPROPERTY(EditAnywhere)
	TArray<FChangeCameraData> Cameras;

	// 현재 카메라 인덱스
	int32 NowCameraIndex;

	UPROPERTY(EditAnywhere)
	float TimeToNextCameraChange;
};
