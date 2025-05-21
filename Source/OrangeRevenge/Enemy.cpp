// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->bUseRVOAvoidance = true;
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
}

AActor* AEnemy::FindClosestPatrolPoint() const
{
	if (!PatrolPath || PatrolPath->PatrolPoints.IsEmpty())
	{
		return nullptr;
	}

	AActor* ClosestPoint = nullptr;
	float MinDistanceSq = TNumericLimits<float>::Max();

	FVector EnemyLocation = GetActorLocation();

	for (AActor* PatrolPoint : PatrolPath->PatrolPoints)
	{
		if (!PatrolPoint) continue;

		float DistSq = FVector::DistSquared(EnemyLocation, PatrolPoint->GetActorLocation());
		if (DistSq < MinDistanceSq)
		{
			MinDistanceSq = DistSq;
			ClosestPoint = PatrolPoint;
		}
	}

	return ClosestPoint;
}

void AEnemy::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AOrangeRevengeCharacter* Character = Cast<AOrangeRevengeCharacter>(OtherActor);
	if (Character && OtherComp == Character->GetRootComponent())
	{
		FVector EnemyLocation = GetActorLocation();
		FVector CharacterLocation = Character->GetActorLocation();

		if (CharacterLocation.Z < (EnemyLocation.Z + 20.0f))
		{
			Character->DecreaseHealth();
		}
		else
		{
			Character->LaunchCharacter(FVector(0.f, 0.f, 1000.f), true, true);

			if (Defeate)
			{
				UGameplayStatics::PlaySound2D(GetWorld(), Defeate);
			}
		}

		Destroy();
	}
}