// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraDirectorStruct.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACameraDirectorStruct::ACameraDirectorStruct()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Camera Change (배열 카메라)
	NowCameraIndex = 0;
}

// Called when the game starts or when spawned
void ACameraDirectorStruct::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACameraDirectorStruct::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float TimeBetweenCameraChange = 2.0f;	// 카메라 사이간 시간 변화.
	const float SmoothBlendTime = 0.75f;		// 블랜딩 타임.

	TimeToNextCameraChange -= DeltaTime;

	if (TimeToNextCameraChange <= 0)
	{
		FChangeCameraData NowCamera = Cameras[NowCameraIndex];

		TimeToNextCameraChange += NowCamera.TimeBetweenCameraChange;

		// 카메라를 전환하는 코드.

		// 플레이어의 콘트롤 액터를 찾음.(로컬 플레이어)
		APlayerController* controller = UGameplayStatics::GetPlayerController(this, 0);

		if (controller)
		{
			if (controller->GetViewTarget() != NowCamera.Camara && (NowCamera.Camara != nullptr))
			{
				// 카메라의 연출 종류
				if (NowCamera.SmoothBlendTime <= 0.0f)		// 컷신 카메라
				{
					// 다음 카메라를 컷 해서 들어간다.
					controller->SetViewTarget(NowCamera.Camara);
				}
				else
				{
					// 다음 카메라로 부드럽게 블랜딩 한다.
					controller->SetViewTargetWithBlend(NowCamera.Camara, NowCamera.SmoothBlendTime);
				}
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