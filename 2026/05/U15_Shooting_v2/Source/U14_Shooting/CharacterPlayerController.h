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

protected:
	// 발사체 슈팅
	void ShootingProjectile();

protected:
	// 발사체 슈팅.  (연사 시작) - 타이머 연동.
	void BeginShootingProjectile();

	// 발사체 슈팅.  (연사 끝) - 타이머 연동.
	void EndShootingProjectile();
};
