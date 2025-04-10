// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CustomCharacterMovementComponent.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UCustomCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	virtual void ProcessLanded(const FHitResult& Hit, float remainingTime, int32 Iterations) override;

	virtual void HandleImpact(const FHitResult& Hit, float TimeSlice = 0.f, const FVector& MoveDelta = FVector::ZeroVector) override;

	UPROPERTY(BlueprintReadOnly, Category = "Custom")
	FVector LastValidVelocity;

	UPROPERTY(BlueprintReadOnly, Category = "Custom")
	float OriginalMaxWalkSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "Custom")
	float OriginalMaxAcceleration;

	UPROPERTY(BlueprintReadOnly, Category = "Custom")
	float OriginalJumpZVelocity;

	void StartRestoreSpeedTimer();

private:
	FTimerHandle RestoreSpeedTimer;

	void RestoreOriginalSpeed();
};
