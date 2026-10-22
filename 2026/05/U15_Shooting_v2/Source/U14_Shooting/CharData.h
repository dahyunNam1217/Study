// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "CharData.generated.h"

USTRUCT(BlueprintType)
struct FCharData
{
	GENERATED_USTRUCT_BODY()

public:
	FCharData() : Speed(1000.0f), ShootingInterval(1.0f)
	{
	}

public:
	// 발사체 클래스
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharData")
	//class AProjectileBase* ProjectileClass;
	TSubclassOf<class AProjectileBase> ProjectileClass;
	// 해당 클래스를 포함하여 상속받는 모든 클래스를 값으로 설정할수 있음. TSubclassOf

	// 발사체 스피드
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharData")
	float Speed;

	//-------------------------------------------------------------------
	// 발사체 발사 간격 (인터벌)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharData")
	float ShootingInterval;
};

/**
 * 
 */
class U14_SHOOTING_API CharData		// 상속없이 C++ 만듦.
{
public:
	CharData();
	~CharData();
};
