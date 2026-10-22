// Fill out your copyright notice in the Description page of Project Settings.


#include "PawnWithCamera.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
APawnWithCamera::APawnWithCamera()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 컴포넌트 생성
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));

	// 컴포넌트 붙이기
	StaticMeshComp->SetupAttachment(RootComponent);
	SpringArmComp->SetupAttachment(StaticMeshComp);
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);

	// 스프링 암
	SpringArmComp->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 50.0f), FRotator(-60.0f, 0.0f, 0.0f));
	SpringArmComp->TargetArmLength = 400.0f;
	SpringArmComp->bEnableCameraLag = true;
	SpringArmComp->CameraLagSpeed = 3.0f;

	// 콘트롤 
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	// 추가 : 속도 증가.
	SpeedFactor = 1.0f;
}

// Called when the game starts or when spawned
void APawnWithCamera::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APawnWithCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//	ZoomIn 버튼이 눌리면 줌인 하고, ZoomOut 버튼이 눌리면 줌 아웃.
	if (bZoomingIn)
	{
		ZoomFactor += DeltaTime / 0.5f;		// 0.5초 줌인
	}
	else
	{
		ZoomFactor -= DeltaTime / 0.25f;	// 0.25초 줌아웃
	}
	ZoomFactor = FMath::Clamp<float>(ZoomFactor, 0.0f, 1.0f);

	// ZoomFactor를 기반으로 카메라의 FOV 및 SpringArm 의 길이를 처리.
	CameraComp->FieldOfView = FMath::Lerp<float>(90.0f, 60.0f, ZoomFactor);
	SpringArmComp->TargetArmLength = FMath::Lerp<float>(400.0f, 300.0f, ZoomFactor);

	// #02. 마우스 카메라 회전 (액터의 Yaw)
	{
		FRotator NewRotation = GetActorRotation();
		NewRotation.Yaw += CameraInput.X;
		SetActorRotation(NewRotation);
	}
	// 카메라 pitch 회전
	{
		FRotator NewRotation = SpringArmComp->GetComponentRotation();
		NewRotation.Pitch = FMath::Clamp(NewRotation.Pitch + CameraInput.Y, -80.0f, -15.0f);
		SpringArmComp->SetWorldRotation(NewRotation);
	}

	//// #01. 액터의 이동 처리
	//if (!MovementInput.IsZero())
	//{
	//	MovementInput = MovementInput.GetSafeNormal() * 100.0f;
	//	FVector NewLocation = GetActorLocation();
	//	NewLocation += GetActorForwardVector() * MovementInput.X * DeltaTime;
	//	NewLocation += GetActorRightVector() * MovementInput.Y * DeltaTime;
	//	SetActorLocation(NewLocation);
	//}

	//// #03. 액터의 이동 처리 + 달리기 추가!!
	//if (!MovementInput.IsZero())
	//{
	//	// 달리기 추가,
	//	MovementInput = MovementInput.GetSafeNormal() * 100.0f * SpeedFactor;
	//	FVector NewLocation = GetActorLocation();
	//	NewLocation += GetActorForwardVector() * MovementInput.X * DeltaTime;
	//	NewLocation += GetActorRightVector() * MovementInput.Y * DeltaTime;
	//	SetActorLocation(NewLocation);
	//}

	// #04. 액터의 이동 처리 + 달리기 추가!! + 카메라 추가 처리.. (자동 회전)
	FVector DesiredForward = GetActorForwardVector();

	if (!MovementInput.IsZero())
	{
		// 달리기 추가,
		MovementInput = MovementInput.GetSafeNormal() * 100.0f * SpeedFactor;
		
		DesiredForward = FVector(MovementInput.X, MovementInput.Y, 0.0f);

		FVector NewLocation = GetActorLocation();
		NewLocation += GetActorForwardVector() * MovementInput.X * DeltaTime;
		NewLocation += GetActorRightVector() * MovementInput.Y * DeltaTime;
		SetActorLocation(NewLocation);
	}

	{
		FRotator CurrentRotation = SpringArmComp->GetComponentRotation();
		FRotator DesiredRotation = DesiredForward.Rotation();

		DesiredRotation.Pitch = CameraPitch;

		FRotator NewRotation = FMath::RInterpTo(CurrentRotation, DesiredRotation, DeltaTime, CameraAutoRotationSpeed);	// 보간 속도
		SpringArmComp->SetWorldRotation(NewRotation);
	}
}

// Called to bind functionality to input
void APawnWithCamera::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	InputComponent->BindAction("ZoomIn", IE_Pressed, this, &APawnWithCamera::ZoomIn);
	InputComponent->BindAction("ZoomOut", IE_Pressed, this, &APawnWithCamera::ZoomOut);
		
	InputComponent->BindAxis("MoveForward", this, &APawnWithCamera::MoveForward);
	InputComponent->BindAxis("MoveRight", this, &APawnWithCamera::MoveRight);
	InputComponent->BindAxis("CameraPitch", this, &APawnWithCamera::PitchCamera);
	InputComponent->BindAxis("CameraYaw", this, &APawnWithCamera::YawCamera);

	// 달리기 추가
	InputComponent->BindAction("Sprint", IE_Pressed, this, &APawnWithCamera::StartSprint);
	InputComponent->BindAction("Sprint", IE_Released, this, &APawnWithCamera::StopSprint);
}

void APawnWithCamera::MoveForward(float AxisValue) 
{
	MovementInput.X = FMath::Clamp<float>(AxisValue, -1.0f, 1.0f);
}

void APawnWithCamera::MoveRight(float AxisValue) 
{
	MovementInput.Y = FMath::Clamp<float>(AxisValue, -1.0f, 1.0f);
}

void APawnWithCamera::PitchCamera(float AxisValue) 
{
	CameraInput.Y = AxisValue;

	// 추가
	CameraPitch = FMath::Clamp(CameraPitch + AxisValue, -80.0f, -15.0f);
}

void APawnWithCamera::YawCamera(float AxisValue) 
{
	CameraInput.X = AxisValue;
}

void APawnWithCamera::ZoomIn() 
{
	bZoomingIn = true;
}

void APawnWithCamera::ZoomOut() 
{
	bZoomingIn = false;
}

void APawnWithCamera::StartSprint()
{
	SpeedFactor = 3.0f;
}

void APawnWithCamera::StopSprint()
{
	SpeedFactor = 1.0f;
}
