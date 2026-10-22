// Copyright Epic Games, Inc. All Rights Reserved.

#include "M07_TPSGameMode.h"
#include "M07_TPSCharacter.h"
#include "UObject/ConstructorHelpers.h"

AM07_TPSGameMode::AM07_TPSGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
