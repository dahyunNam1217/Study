// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraDirector.h"
#include "Kismet/GameplayStatics.h"
//#include <Kismet/GameplayStatics.h>

// Sets default values
ACameraDirector::ACameraDirector()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Camera Change (배열 카메라)
	NowCameraIndex = 0;
}

// Called when the game starts or when spawned
void ACameraDirector::BeginPlay()
{
	Super::BeginPlay();
	
}

/*
// Called every frame  (카메라가 2개인 경우)
void ACameraDirector::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float TimeBetweenCameraChange = 2.0f;	// 카메라 사이간 시간 변화.
	const float SmoothBlendTime = 0.75f;		// 블랜딩 타임.

	TimeToNextCameraChange -= DeltaTime;

	if (TimeToNextCameraChange <= 0)
	{
		TimeToNextCameraChange += TimeBetweenCameraChange;

		// 카메라를 전환하는 코드.

		// 플레이어의 콘트롤 액터를 찾음.(로컬 플레이어)
		APlayerController* controller = UGameplayStatics::GetPlayerController(this, 0);

		if (controller)
		{
			if (controller->GetViewTarget() != CamaraOne && (CamaraOne != nullptr))
			{
				// 1번 카메라를 컷 해서 들어간다.
				controller->SetViewTarget(CamaraOne);
			}
			else if (controller->GetViewTarget() != CamaraTwo && (CamaraTwo != nullptr))
			{
				// 2번 카메라로 부드럽게 블랜딩 한다.
				controller->SetViewTargetWithBlend(CamaraTwo, SmoothBlendTime);
			}
		}
	}
}
*/

// Called every frame  (카메라가 배열인 경우)
void ACameraDirector::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float TimeBetweenCameraChange = 2.0f;	// 카메라 사이간 시간 변화.
	const float SmoothBlendTime = 0.75f;		// 블랜딩 타임.

	TimeToNextCameraChange -= DeltaTime;

	if (TimeToNextCameraChange <= 0)
	{
		AActor* NowCamera = Cameras[NowCameraIndex];

		TimeToNextCameraChange += TimeBetweenCameraChange;

		// 카메라를 전환하는 코드.

		// 플레이어의 콘트롤 액터를 찾음.(로컬 플레이어)
		APlayerController* controller = UGameplayStatics::GetPlayerController(this, 0);

		if (controller)
		{
			if (controller->GetViewTarget() != NowCamera && (NowCamera != nullptr))
			{
				// 1번 카메라를 컷 해서 들어간다.
				controller->SetViewTarget(NowCamera);
			}
		}

		// 다음 카메라를 지정;
		NowCameraIndex++;

		if (NowCameraIndex >= Cameras.Num())
		{
			// 처음 카메라로..
			NowCameraIndex = 0;
		}
	}
}