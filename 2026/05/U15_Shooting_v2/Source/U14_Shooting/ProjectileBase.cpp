// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileBase.h"
#include "CharacterEnemy.h"
#include "Components/SphereComponent.h"
//#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AProjectileBase::AProjectileBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 충돌체
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->OnComponentBeginOverlap.AddDynamic(this, &AProjectileBase::OnBeginOverlapCollision);
	RootComponent = Collision;

	// 메쉬
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);

	// 발사체 무브먼트
	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->ProjectileGravityScale = 0.0f;
	Movement->UpdatedComponent = RootComponent;
}

// Called when the game starts or when spawned
void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	// 생존 시간
	//SetLifeSpan(3.0f);	
}

// Called every frame
void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectileBase::OnBeginOverlapCollision(UPrimitiveComponent* HitComp, AActor* OtherActor,	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACharacterEnemy* enemy = Cast<ACharacterEnemy>(OtherActor);

	if (enemy == nullptr)
		return;

	enemy->Destroy();
}

void AProjectileBase::SetVelocity(float Speed, FVector Dir)
{
	Movement->Velocity = Dir * Speed;
}