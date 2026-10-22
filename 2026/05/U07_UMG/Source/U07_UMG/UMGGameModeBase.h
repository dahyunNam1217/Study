// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UMGGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class U07_UMG_API AUMGGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:

	//// Caption!!
	//UDamageType* dmgType;	//  인스턴스(이미 생성된 오브젝트)를 가리킴!  
	//						//  이미 생성된 오브젝트를 reference 하거나 null 을 가리킴.

	//UClass* DamageType;		// 클래스를 가리킴
	//						// 새 개체를 만드는제 사용.

	//TSubclassOf<UDamageType> DamageType;	// 클래스를 가리킴
	//										// 새로운 개체를 만드는데 세부 정보 패널은 
	//										// UDamage에서 파생된 클래스만 나열한다.


	UFUNCTION(BlueprintCallable, Category = "UMG_GAME")
	void ChangeMenuWidget(TSubclassOf<UUserWidget> NewWidgetClass);	
	// 템플릿 인자로 받은 타입이 상속받은 타입인지를 런타임중에 확인하도록 도와준다.
	// TSubclassOf 는 UClass 유형의 안전성을 보장해 주는 템플릿 클래스입니다.	

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UMG_GAME")
	TSubclassOf<UUserWidget> StartingWidgetClass;

	UPROPERTY()
	UUserWidget* CurrentWidget;
};
