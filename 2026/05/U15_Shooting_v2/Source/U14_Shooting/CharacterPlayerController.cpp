// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayerController.h"
#include "CharacterBasePawn.h"

void ACharacterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// 이동(바인딩)
	InputComponent->BindAxis("MoveUpDown", this, &ACharacterPlayerController::MoveUpDown);
	InputComponent->BindAxis("MoveLeftRight", this, &ACharacterPlayerController::MoveLeftRight);

	//// 슈팅 (단발)
	//InputComponent->BindAction("Shooting", EInputEvent::IE_Pressed, this, &ACharacterPlayerController::ShootingProjectile);

	// 슈팅 (연사) = 누르고 있으면 계속 발사. 떼면 정지.
	InputComponent->BindAction("Shooting", EInputEvent::IE_Pressed, this, &ACharacterPlayerController::BeginShootingProjectile);
	InputComponent->BindAction("Shooting", EInputEvent::IE_Released, this, &ACharacterPlayerController::EndShootingProjectile);
}

void ACharacterPlayerController::MoveUpDown(float value)
{
	ACharacterBasePawn* character = Cast<ACharacterBasePawn>(GetPawn());

	if (character == nullptr)
		return;

	FVector dir(0.0f, 1.0f, 0.0f);
	character->AddMovementInput(dir, value);
}

void ACharacterPlayerController::MoveLeftRight(float value)
{
	ACharacterBasePawn* character = Cast<ACharacterBasePawn>(GetPawn());

	if (character == nullptr)
		return;

	FVector dir(-1.0f, 0.0f, 0.0f);
	character->AddMovementInput(dir, value);
}

void ACharacterPlayerController::ShootingProjectile()
{
	ACharacterBasePawn* character = Cast<ACharacterBasePawn>(GetPawn());

	if (character == nullptr)
		return;

	character->ShootingProjectile();
}

void ACharacterPlayerController::BeginShootingProjectile()
{
	ACharacterBasePawn* character = Cast<ACharacterBasePawn>(GetPawn());

	if (character == nullptr)
		return;

	character->BeginShootingProjectile();
}

void ACharacterPlayerController::EndShootingProjectile()
{
	ACharacterBasePawn* character = Cast<ACharacterBasePawn>(GetPawn());

	if (character == nullptr)
		return;

	character->EndShootingProjectile();
}