// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CharData.h"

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
	// 캐릭터 데이터
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character")
	FCharData CharData;

protected:
	// 슈팅 타이머 핸들.. (연사를 위해)
	FTimerHandle ShootingTimerHandle;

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
	UFUNCTION()
	void OnBeginOverlapCollision(class UPrimitiveComponent* HitComp, class AActor* OtherActor,
		class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	// 무브먼트 컴포넌트
	virtual class UPawnMovementComponent* GetMovementComponent() const override;

public:
	// 발사체 슈팅.  (단발)
	virtual void ShootingProjectile();

public:
	// 발사체 슈팅.  (연사 시작) - 타이머 연동.
	void BeginShootingProjectile();

	// 발사체 슈팅.  (연사 끝) - 타이머 연동.
	void EndShootingProjectile();
};


