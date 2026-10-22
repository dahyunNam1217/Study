// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "FPSProjectile.h"

// Sets default values
AFPSCharacter::AFPSCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// FPS 카메라
	FPSCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	// 카메라 컴포넌트를 캡슐 컴포넌트에 붙인다.
	FPSCameraComponent->SetupAttachment(GetCapsuleComponent());
	// 카메라 위치를 위쪽으로 살짝 올린다. (눈높이)
	FPSCameraComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f + BaseEyeHeight));
	// 폰이 카메라 로테이션을 제어하도록 허용한다.
	FPSCameraComponent->bUsePawnControlRotation = true;

	// 일인칭 메시 컴포넌트
	FPSMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
	// 나만 본다. (소유 플레이어만 이 메시를 볼수 있음)
	FPSMesh->SetOnlyOwnerSee(true);
	// FPSMesh를 FPS 카메라에 붙인다.
	FPSMesh->SetupAttachment(FPSCameraComponent);

	// 동적 그림자를 끈다.
	FPSMesh->bCastDynamicShadow = false;
	// 그림자 끈다
	FPSMesh->CastShadow = false;

	// 소유 플레이어가 (삼인칭)몸통은 안본다.
	GetMesh()->SetOwnerNoSee(true);
}

// Called when the game starts or when spawned
void AFPSCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("FPS Character"));
	}
}

// Called every frame
void AFPSCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AFPSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// "movement" 바인딩
	InputComponent->BindAxis("MoveForward", this, &AFPSCharacter::MoveForward);
	InputComponent->BindAxis("MoveRight", this, &AFPSCharacter::MoveRight);

	// "Turn" , "LookUp" 바인딩
	InputComponent->BindAxis("Turn", this, &AFPSCharacter::AddControllerYawInput);
	InputComponent->BindAxis("LookUp", this, &AFPSCharacter::AddControllerPitchInput);

	// "Jump" 바인딩
	InputComponent->BindAction("Jump", IE_Pressed, this, &AFPSCharacter::StartJump);
	InputComponent->BindAction("Jump", IE_Released, this, &AFPSCharacter::StopJump);

	// "Fire" 바인딩
	InputComponent->BindAction("Fire", IE_Pressed, this, &AFPSCharacter::Fire);
}


void AFPSCharacter::MoveForward(float AxisValue)
{
	// 어느쪽이 전방인지 알아내서, 플레이어가 그 방향으로 이동하고자 하는 처리.
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	AddMovementInput(Direction, AxisValue);
}

void AFPSCharacter::MoveRight(float AxisValue)
{
	// 어느쪽이 오른쪽 방향인지 알아내서, 플레이어가 그 방향으로 이동하고자 하는 처리.
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);
	AddMovementInput(Direction, AxisValue);
}

void AFPSCharacter::StartJump()
{
	bPressedJump = true;
}

void AFPSCharacter::StopJump()
{
	bPressedJump = false;
}

void AFPSCharacter::Fire()
{
	// 발사체 클래스 확인
	if (ProjectileClass)
	{
		// 카메라의 트랜스폼을 구합니다. (해당 캐릭터 시점의 정보를 얻어온다) -> 프로젝타일의 시작 위치를 얻어온다.
		FVector CameraLocation;
		FRotator CameraRotation;
		GetActorEyesViewPoint(CameraLocation, CameraRotation);

		// MuzzleOffset 을 카메라 스페이스 에서 월드 스페이스로 변환합니다.
		FVector MuzzleLocation = CameraLocation + FTransform(CameraRotation).TransformFVector4(MuzzleOffset);
		FRotator MuzzleRotation = CameraRotation;

		// 조준을 살짝 위로 올려줍니다.
		MuzzleRotation.Pitch += 10.0f;

		// 현재 캐릭터가 속한 월드를 반환.
		UWorld* World = GetWorld();
		if (World)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();

			// 총구 위치에 발사체를 스폰 시킵니다.
			AFPSProjectile* Projectile = World->SpawnActor< AFPSProjectile>(ProjectileClass, MuzzleLocation, MuzzleRotation, SpawnParams);

			if (Projectile)
			{
				// 발사 방향을 적용 시킨다.
				FVector LuanchDirection = MuzzleRotation.Vector();
				Projectile->FireInDirection(LuanchDirection);
			}
		}
	}
}
