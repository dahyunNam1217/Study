// Fill out your copyright notice in the Description page of Project Settings.


#include "CollidingPawnMovementComponent.h"

void UCollidingPawnMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// 소유하고 있는 폰? 유효한 컴포넌트 인지? 이동이 가능한지 체크
	if (!PawnOwner || !UpdatedComponent || ShouldSkipUpdate(DeltaTime))
	{
		return;
	}

	// 	ACollidingPawn::Tick 에 설정한 무브먼트 백터를 구한 후 처리한다. (백터를 가져온뒤 지운다.)
	FVector DesiredMovementThisFrame = ConsumeInputVector().GetClampedToMaxSize(1.0f) * DeltaTime * 150.0f;		// 히드코딩 : 속도 150
	if (!DesiredMovementThisFrame.IsNearlyZero())
	{
		FHitResult Hit;
		// 언리얼 엔진 물리를 사용하여 솔리드 장벽을 통과하지 않고 폰 이동 컴포넌트를 움직인다.
		SafeMoveUpdatedComponent(DesiredMovementThisFrame, UpdatedComponent->GetComponentRotation(), true, Hit);

		// 무언가에 부딪힌 경우 슬라이스 이동.
		if (Hit.IsValidBlockingHit())
		{
			// 멈추거나 달라붙는게 아니라, 충돌이 발생할때 부드럽게 표면을 따라 이동.(관련된 계산 & 피직스 처리해줌)
			SlideAlongSurface(DesiredMovementThisFrame, 1.0f - Hit.Time, Hit.Normal, Hit);
		}
	}
}
