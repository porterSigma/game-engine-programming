// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomCharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

// Called when the game starts or when spawned
void UCustomCharacterMovementComponent::BeginPlay()
{
	OriginalMaxWalkSpeed = MaxWalkSpeed;
	OriginalMaxAcceleration = MaxAcceleration;
	OriginalJumpZVelocity = JumpZVelocity;
	Super::BeginPlay();
}

void UCustomCharacterMovementComponent::ProcessLanded(const FHitResult& Hit, float remainingTime, int32 Iterations)
{
	LastValidVelocity = Velocity;

	Super::ProcessLanded(Hit, remainingTime, Iterations);
}

void UCustomCharacterMovementComponent::HandleImpact(const FHitResult& Hit, float TimeSlice, const FVector& MoveDelta)
{
	LastValidVelocity = Velocity;

	Super::HandleImpact(Hit, TimeSlice, MoveDelta);
}

void UCustomCharacterMovementComponent::StartRestoreSpeedTimer()
{
	if (!GetWorld()->GetTimerManager().IsTimerActive(RestoreSpeedTimer))
	{
		GetWorld()->GetTimerManager().SetTimer(RestoreSpeedTimer, this, &UCustomCharacterMovementComponent::RestoreOriginalSpeed, 0.02f, true);
	}
}

void UCustomCharacterMovementComponent::RestoreOriginalSpeed()
{
	if (IsMovingOnGround())
	{
		MaxWalkSpeed = FMath::FInterpTo(MaxWalkSpeed, OriginalMaxWalkSpeed, GetWorld()->GetDeltaSeconds(), 5.0f);
		MaxAcceleration = FMath::FInterpTo(MaxAcceleration, OriginalMaxAcceleration, GetWorld()->GetDeltaSeconds(), 5.0f);

		if (FMath::IsNearlyEqual(MaxWalkSpeed, OriginalMaxWalkSpeed, 5.0f) && FMath::IsNearlyEqual(MaxAcceleration, OriginalMaxAcceleration, 1.0f))
		{
			MaxWalkSpeed = OriginalMaxWalkSpeed;
			MaxAcceleration = OriginalMaxAcceleration;
			GetWorld()->GetTimerManager().ClearTimer(RestoreSpeedTimer);
		}
	}
}