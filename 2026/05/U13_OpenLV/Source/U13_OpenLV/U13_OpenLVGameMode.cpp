// Copyright Epic Games, Inc. All Rights Reserved.

#include "U13_OpenLVGameMode.h"
#include "U13_OpenLVCharacter.h"
#include "UObject/ConstructorHelpers.h"

AU13_OpenLVGameMode::AU13_OpenLVGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
