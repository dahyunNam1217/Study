// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerMovementComponent.h"

void UPlayerMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (PawnOwner == nullptr || UpdatedComponent == nullptr || ShouldSkipUpdate(DeltaTime) == true)
		return;

	FVector DesiredMovementThisFrame = ConsumeInputVector().GetClampedToMaxSize(1.0f) * DeltaTime * 300.0f;

	if (DesiredMovementThisFrame.IsNearlyZero() == false)
	{
		FHitResult Hit;
		SafeMoveUpdatedComponent(DesiredMovementThisFrame, UpdatedComponent->GetRelativeRotation(), true, Hit);

		// 만약 무언가 충돌했다면 더이상 움직이지 않도록 충돌 위치로 미끄러트린다.
		if (Hit.IsValidBlockingHit() == true)
			SlideAlongSurface(DesiredMovementThisFrame, 1.0f - Hit.Time, Hit.Normal, Hit);
	}
}
