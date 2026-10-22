// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CharacterPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class U14_SHOOTING_API ACharacterPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void SetupInputComponent() override;

protected:
	// 캐릭터 상하 이동
	void MoveUpDown(float value);

	// 캐릭터 좌우 이동
	void MoveLeftRight(float value);
};
