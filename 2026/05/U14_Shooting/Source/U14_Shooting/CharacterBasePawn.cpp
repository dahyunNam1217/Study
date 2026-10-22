// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterBasePawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlayerMovementComponent.h"

// Sets default values
ACharacterBasePawn::ACharacterBasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 충돌체
	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	Collision->OnComponentBeginOverlap.AddDynamic(this, &ACharacterBasePawn::OnBeginOverlapCollision);
	RootComponent = Collision;

	// 캐릭터 메쉬
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);

	// 무브먼트
	Movement = CreateDefaultSubobject<UPlayerMovementComponent>(TEXT("Movement"));
	Movement->UpdatedComponent = RootComponent;
}

// Called when the game starts or when spawned
void ACharacterBasePawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACharacterBasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACharacterBasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACharacterBasePawn::OnBeginOverlapCollision(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

UPawnMovementComponent* ACharacterBasePawn::GetMovementComponent() const
{
	return Movement;
}

