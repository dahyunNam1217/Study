// Fill out your copyright notice in the Description page of Project Settings.


#include "ClickMoveCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AClickMoveCharacter::AClickMoveCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;	// 시작하자 마자 틱 사용.

	// 캡슐 콜리전
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// 캐릭터가 카메라의 회전을 따라서 하지 않도록.
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	// 캐릭터 무브먼트 (캐릭터의 이동방향과 현재 캐릭터 방향이 달라도 바로 이동)
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 640.0f, 0.0f); // Yaw 축을 기준으로 캐릭터를 초당 속도로 회전 시키도록한다.
	GetCharacterMovement()->bConstrainToPlane = true;	// 캐릭터의 이동을 평면으로만 제한.
	GetCharacterMovement()->bSnapToPlaneAtStart = true;	// 시작할때 캐릭터의 위치가 평면을 벗어난 상태라면가까운 평면에 붙여라.

	// 스프링암 생성. 캐릭터와의 거리 & 각도를 조절.
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraSpringArm"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->SetUsingAbsoluteRotation(true);	// 스프링암의 회전이 월드 좌표계의 회전을 따른다.
	SpringArmComponent->TargetArmLength = 800.0f;
	SpringArmComponent->SetRelativeRotation(FRotator(-60.0f, 45.0f, 0.0f));
	SpringArmComponent->bDoCollisionTest = false;	// 벽에 닿으면 계산을 통해 카메라와 캐릭터의 거리를 자동으로 좁힘.

	// 카메라
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;	// 카메라의 회전이 폰의 회전에 영향을 주지 않도록 한다.
}

// Called when the game starts or when spawned
void AClickMoveCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AClickMoveCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AClickMoveCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

