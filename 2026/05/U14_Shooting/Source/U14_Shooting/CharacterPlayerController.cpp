// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayerController.h"
#include "CharacterBasePawn.h"

void ACharacterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// 이동(바인딩)
	InputComponent->BindAxis("MoveUpDown", this, &ACharacterPlayerController::MoveUpDown);
	InputComponent->BindAxis("MoveLeftRight", this, &ACharacterPlayerController::MoveLeftRight);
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
