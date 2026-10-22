// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AFPSProjectile::AFPSProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	if (!RootComponent)
	{
		RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("ProjectileSceneComponent"));
	}

	if (!CollisionComponent)
	{
		// 구체를 단순 콜리전으로 사용
		CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));

		// (추가) CollisionComponent 정의 (커스텀)
		CollisionComponent->BodyInstance.SetCollisionProfileName(TEXT("Projectile"));

		// (추가) 컴포넌트가 어딘가에 부딫힐때 호출되는 함수. CollisionComponent 반응 (OnHit 함수 적용)
		CollisionComponent->OnComponentHit.AddDynamic(this, &AFPSProjectile::OnHit);

		// 반경 설정
		CollisionComponent->InitSphereRadius(15.0f);
		// 루트 컴포넌트 설정
		RootComponent = CollisionComponent;
	}

	if (!ProjectileMovementComponent)
	{
		// ProjectileMovementComponent를 사용하여 발사체의 운동값을 조절.
		ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));

		ProjectileMovementComponent->SetUpdatedComponent(CollisionComponent);
		ProjectileMovementComponent->InitialSpeed = 3000.0f;
		ProjectileMovementComponent->MaxSpeed = 3000.0f;
		ProjectileMovementComponent->bRotationFollowsVelocity = true;	//	이동방향에 따라 회전하는 동작.
		ProjectileMovementComponent->bShouldBounce = true;				//	반동 여부 (튕기는)
		ProjectileMovementComponent->Bounciness = 0.3f;					//	반동값 (튕기는)
		ProjectileMovementComponent->ProjectileGravityScale = 0.0f;		//	무중력..(중력영향 안받음)
	}


	if (!ProjectileMeshComponent)
	{
		ProjectileMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMeshComponent"));
		static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Game/_Study/Mesh/Sphere.Sphere"));
		if (Mesh.Succeeded())
		{
			ProjectileMeshComponent->SetStaticMesh(Mesh.Object);
		}

		static ConstructorHelpers::FObjectFinder<UMaterial> Material(TEXT("/Game/_Study/Mesh/MAT_Color.MAT_Color"));
		if (Material.Succeeded())
		{
			ProjectileMaterialInstance = UMaterialInstanceDynamic::Create(Material.Object, ProjectileMeshComponent);
		}

		ProjectileMeshComponent->SetMaterial(0, ProjectileMaterialInstance);
		ProjectileMeshComponent->SetRelativeScale3D(FVector(0.09f, 0.09f, 0.09f));
		ProjectileMeshComponent->SetupAttachment(RootComponent);
	}

	//// 3초뒤 제거됩니다.
	//InitialLifeSpan = 3.0f;		// 언리얼 버전별로 다름.  U5.3버전에서는 동작.  U4. 이후버전은 다름..  약간 비추!!
}

// Called when the game starts or when spawned
void AFPSProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	// 3초뒤 제거됩니다.
	SetLifeSpan(3.0f);		// 엔진 추구미. 99% 동작.. 추천!!!
}

// Called every frame
void AFPSProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// 발사 방향으로 발사체 속도를 초기화 하는 함수.
void AFPSProjectile::FireInDirection(const FVector& ShootDirection)
{
	// 매개변수로 받은 방향과 초기 속도를 곱해서 속도에 넣어준다.
	ProjectileMovementComponent->Velocity = ShootDirection * ProjectileMovementComponent->InitialSpeed;
}

void AFPSProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor != this && OtherComponent->IsSimulatingPhysics())
	{
		OtherComponent->AddImpulseAtLocation(ProjectileMovementComponent->Velocity * 100.0f, Hit.ImpactPoint);
	}
	// 취향..
	//Destroy();
}

