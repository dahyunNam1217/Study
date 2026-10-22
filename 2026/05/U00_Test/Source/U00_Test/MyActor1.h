// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"


// .. 여기다 추가!!


#include "MyActor1.generated.h"		//	최하단... (무조건!!)
//#include ""  <-- 절대 안됨!!

UCLASS()
class U00_TEST_API AMyActor1 : public AActor
{
	GENERATED_BODY()

public:

	/*
	// 내부 코드 형식
	int a = 10;
	int8 i8;
	int32 i32;
	int64 i64;

	uint8 ui8;
	uint32 ui32;
	uint64 ui64;

	float f;
	double d;

	FString str;

	bool b;
	*/

	// 지정자 모음 (	UPROPERTY / UFUNCTION )
	
	// Blueprintable;		// 블루프린트로 확장 시킬수 있다.
	// BlueprintReadOnly;	// 블루프린트에서 읽을수는 있지만 쓰기는 불가능하다.
	// EditAnywhere;		// 인스턴스의 프로퍼티 창에서 수정할 수 있다.
	// Category;			// 섹션 정리용
	// BlueprintCallable;	// 블루프린트에서 호출할 수 있다.
	   
	// BlueprintAuthorityOnly;			// 네트워크 권한(서버 권한)이 있는 블루프린트 코드만 실행이 됩니다.
	// BlueprintNativeEvent;			// 블루프린트로 덮어쓰도록 디자인 되어있지만, 기본 수정도 가능할 경우 사용.
	// BlueprintImplementableEvent;	// (함수) 블루프린트 또는 레벨 블루프린트에서 구현할수 있다.


	// TotalDamage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	int32 TotalDamage;
	
	// DamageTimeInSecond
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float DamageTimeInSecond;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Transient, Category = "Damage")
	float DamagePerSecond;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	FString CharacterName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	bool bAttackable;


public:	
	// Sets default values for this actor's properties
	AMyActor1();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	//// Called every frame
	//virtual void Tick(float DeltaTime) override;

public:
	void FunctionName();

	//void CalculateDPS();

public:
	virtual void PostInitProperties() override;  // 처음 초기화만 한번 호출

	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent);	// 수정 때마다 호출.

public:
	UFUNCTION(BlueprintCallable, Category = "Damage")
	void CalculateDPS();


public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	FString str;

	//// BlueprintImplementableEvent (블루프린트 에서 정의 해라!!)
	//UFUNCTION(BlueprintImplementableEvent, Category = "Damage")
	//void CallFromCpp();

public:	
	UFUNCTION(BlueprintNativeEvent, Category = "Damage")
	void CallFromCpp();

	virtual void CallFromCpp_Implementation();

};
