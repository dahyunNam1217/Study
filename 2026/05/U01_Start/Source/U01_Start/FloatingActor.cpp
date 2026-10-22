// Fill out your copyright notice in the Description page of Project Settings.


#include "FloatingActor.h"

// Sets default values
AFloatingActor::AFloatingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	VisualMesh->SetupAttachment(RootComponent);

	ConstructorHelpers::FObjectFinder<UStaticMesh> CubeVisualAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube"));

	if (CubeVisualAsset.Succeeded())
	{
		VisualMesh->SetStaticMesh(CubeVisualAsset.Object);
		VisualMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	}
}

// Called when the game starts or when spawned
void AFloatingActor::BeginPlay()
{
	Super::BeginPlay();

	// 변수 초기화
	FloatSpeed = 20.0f;
	RotationSpeed = 20.0f;

	VFloatSpeed = FVector(1.0f, 1.0f, 1.0f);	
}

// Called every frame
void AFloatingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//---------------------------------------------------------
	// # 1. 상하 이동

	//FVector NewLocation = GetActorLocation();		//  위치.
	//FRotator NewRotation = GetActorRotation();		//	회전.
	//float RunningTime = GetGameTimeSinceCreation();	 // RunningTime += DeltaTime;

	//float DeltaHeight = FMath::Sin(RunningTime + DeltaTime) - FMath::Sin(RunningTime);
	//NewLocation.Z += DeltaHeight * 20.0f;

	//SetActorLocation(NewLocation);

	//---------------------------------------------------------
	// # 2. 상하 이동 + 회전

	//FVector NewLocation = GetActorLocation();		//  위치.
	//FRotator NewRotation = GetActorRotation();		//	회전.
	//float RunningTime = GetGameTimeSinceCreation();	 // RunningTime += DeltaTime;

	//float DeltaHeight = FMath::Sin(RunningTime + DeltaTime) - FMath::Sin(RunningTime);
	//NewLocation.Z += DeltaHeight * 20.0f;

	////float DeltaRotation = DeltaTime + 20.0f;			// 가중치.  <-- 미친 회전
	//float DeltaRotation = DeltaTime * 20.0f;			// 초당 20도 정도.
	//NewRotation.Yaw += DeltaRotation;

	////SetActorLocation(NewLocation);
	////SetActorRotation(NewRotation);
	//SetActorLocationAndRotation(NewLocation, NewRotation);	// 한번에 처리하는 함수.

	//---------------------------------------------------------
	// # 3. 상하 이동 + 회전 (프로퍼티 입력)

	//FVector NewLocation = GetActorLocation();		//  위치.
	//FRotator NewRotation = GetActorRotation();		//	회전.
	//float RunningTime = GetGameTimeSinceCreation();	 // RunningTime += DeltaTime;

	//float DeltaHeight = FMath::Sin(RunningTime + DeltaTime) - FMath::Sin(RunningTime);
	//NewLocation.Z += DeltaHeight * FloatSpeed;

	////float DeltaRotation = DeltaTime + 20.0f;			// 가중치.  <-- 미친 회전
	//float DeltaRotation = DeltaTime * RotationSpeed;	
	//NewRotation.Yaw += DeltaRotation;

	//SetActorLocationAndRotation(NewLocation, NewRotation);	// 한번에 처리하는 함수.

	//---------------------------------------------------------
	// # 4. 상하 이동 + 회전 (프로퍼티 입력) + 이동 백터 추가!! (x,y,z)

	FVector NewLocation = GetActorLocation();		//  위치.
	FRotator NewRotation = GetActorRotation();		//	회전.
	float CurrentTime = GetGameTimeSinceCreation();	 // RunningTime += DeltaTime;
	VRunningTime = FVector(CurrentTime, CurrentTime, CurrentTime);

	float DeltaX = FMath::Sin(VRunningTime.X + DeltaTime * VFloatSpeed.X) - FMath::Sin(VRunningTime.X);
	float DeltaY = FMath::Sin(VRunningTime.Y + DeltaTime * VFloatSpeed.Y) - FMath::Sin(VRunningTime.Y);
	float DeltaZ = FMath::Sin(VRunningTime.Z + DeltaTime * VFloatSpeed.Z) - FMath::Sin(VRunningTime.Z);

	NewLocation += FVector(DeltaX, DeltaY, DeltaZ) * FloatSpeed;

	//float DeltaRotation = DeltaTime + 20.0f;			// 가중치.  <-- 미친 회전
	float DeltaRotation = DeltaTime * RotationSpeed;
	NewRotation.Yaw += DeltaRotation;

	SetActorLocationAndRotation(NewLocation, NewRotation);	// 한번에 처리하는 함수.
}

