// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CharacterBasePawn.generated.h"

UCLASS()
class U14_SHOOTING_API ACharacterBasePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACharacterBasePawn();

protected:
	// 충돌체
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	class UBoxComponent* Collision;

	// 캐릭터 메시
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	class UStaticMeshComponent* Mesh;

	// 무브먼트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	class UPlayerMovementComponent* Movement;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// 충돌 바인딩 함수.
	void OnBeginOverlapCollision(class UPrimitiveComponent* HitComp, class AActor* OtherActor,
		class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	// 무브먼트 컴포넌트
	virtual class UPawnMovementComponent* GetMovementComponent() const override;
};


