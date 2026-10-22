// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Particles/ParticleSystemComponent.h"    // [언리얼5] 언리얼 CPP 자주쓰는 헤더 정리.txt 참조.

#include "Fire.generated.h"

UCLASS()
class U02_TIMER_API AFire : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFire();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere)
	UParticleSystemComponent* FireParticle;

	UPROPERTY(EditAnywhere)
	int8 FireTime;

	FTimerHandle FireTimerHandle;

public:
	void Combustion();

	UFUNCTION(BlueprintCallable)
	void OffFire();
};
