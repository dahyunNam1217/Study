// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ClickMovePlayerController.generated.h"

/**
 * 
 */
UCLASS()
class U10_CLICKMOVE_API AClickMovePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AClickMovePlayerController();

private:
	bool bClickLeftMouse;

protected:
	// 마우스 조작
	void InputLeftMouseButtonPressed();

	void InputLeftMouseButtonReleased();

	virtual void SetupInputComponent() override;

	// 클릭한 위치로 캐릭터를 이동.
	void SetNewDestination(const FVector Destination);

	// 마우스 커서 아래에 레이트레이스를 쏴서 그 위치를 전달(SetNewDestination 에게)..
	void MoveToMouseCursor();

	virtual void PlayerTick(float DeltaTime) override;
};