// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CollidingPawn.generated.h"

UCLASS()
class U05_COLL_API ACollidingPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACollidingPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 내가 만든거 적용!! 
	// 언리얼엔진의 다른 클래스가 Pawn에 사용중인 UPawnMovementComponent 접근할 떄 사용 !! 오버라이딩!!
	virtual UPawnMovementComponent* GetMovementComponent() const override;

public:
	// Particle
	//class UPapapapap* testest;
	//class UParticleSystemComponent*
	class UParticleSystemComponent* OurParticleSystem;

public:
	// 내가 만든거 선언!!
	UPROPERTY()
	class UCollidingPawnMovementComponent* OurMovementComponent;

public:
	void MoveForward(float AxisValue);

	void MoveRight(float AxisValue);

	void Turn(float AxisValue);

	void ParticleToggle();

};
