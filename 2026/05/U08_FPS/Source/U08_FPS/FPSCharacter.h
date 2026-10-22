// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPSCharacter.generated.h"

UCLASS()
class U08_FPS_API AFPSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AFPSCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	// 전후 처리
	UFUNCTION()
	void MoveForward(float AxisValue);

	// 좌우 처리
	UFUNCTION()
	void MoveRight(float AxisValue);

public:
	// 스페이스 키를 누르면 점프 플래그를 설정합니다.
	UFUNCTION()
	void StartJump();

	// 스페이스 키를 떼면 점프 플래그를 비활성화합니다.
	UFUNCTION()
	void StopJump();

public:
	// FPS 카메라
	UPROPERTY(VisibleAnywhere)
	class UCameraComponent* FPSCameraComponent;

	// 일인칭 사용할 메시
	UPROPERTY(VisibleDefaultsOnly, Category = "Mesh")
	USkeletalMeshComponent* FPSMesh;

public:
	// 발사 처리
	UFUNCTION()
	void Fire();

public:
	// 카메라 위치에서 총구 오프셋
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GamePlay")
	FVector MuzzleOffset;

	// 스폰시킬 프로젝타일 클래스
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<class AFPSProjectile> ProjectileClass;
};
