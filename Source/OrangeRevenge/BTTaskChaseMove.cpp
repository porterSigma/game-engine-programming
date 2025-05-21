// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskChaseMove.h"
#include "Math/UnrealMathUtility.h"
#include "Kismet/GameplayStatics.h"

UBTTaskChaseMove::UBTTaskChaseMove()
{
	NodeName = TEXT("Chase Movement");
	bNotifyTick = true;
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskChaseMove::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	ControlledEnemy = Cast<AEnemy>(AICon->GetPawn());
	if (!ControlledEnemy) return EBTNodeResult::Failed;

	BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return EBTNodeResult::Failed;

	OriginalMaxWalkSpeed = ControlledEnemy->GetCharacterMovement()->MaxWalkSpeed;

	bIsStartingChasing = true;

	return EBTNodeResult::InProgress;
}

void UBTTaskChaseMove::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon || !ControlledEnemy) return;

	TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));

	if (TargetActor == nullptr)
	{
		ControlledEnemy->GetCharacterMovement()->MaxWalkSpeed = OriginalMaxWalkSpeed;

		TargetPoint = Cast<AActor>(BB->GetValueAsObject(TargetPointKey.SelectedKeyName));

		TargetLocation = TargetPoint->GetActorLocation();
		DirectionToTarget = (TargetLocation - ControlledEnemy->GetActorLocation());
	}
	else if (TargetActor->GetActorLocation().Z > (ControlledEnemy->GetActorLocation().Z) + 50 || TargetActor->GetActorLocation().Z < (ControlledEnemy->GetActorLocation().Z) - 50)
	{
		TargetLocation = ControlledEnemy->GetActorLocation();
		DirectionToTarget = (TargetActor->GetActorLocation() - TargetLocation);
	}
	else
	{
		if (bIsStartingChasing)
		{
			UGameplayStatics::PlaySoundAtLocation(this, EnemyChaseSFX, ControlledEnemy->GetActorLocation(), 1.f, 1.f);

			bIsStartingChasing = false;
		}

		if (ControlledEnemy->GetCharacterMovement()->MaxWalkSpeed == OriginalMaxWalkSpeed)
		{
			ControlledEnemy->GetCharacterMovement()->MaxWalkSpeed *= ChaseSpeedMultiplier;
		}

		TargetLocation = TargetActor->GetActorLocation();
		DirectionToTarget = (TargetLocation - ControlledEnemy->GetActorLocation());
	}

	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalLocation(TargetLocation);
	MoveRequest.SetAcceptanceRadius(0.f);

	FNavPathSharedPtr NavPath;
	AICon->MoveTo(MoveRequest, &NavPath);


	DirectionToTarget.Normalize();

	FRotator CurrentRotation = ControlledEnemy->GetActorRotation();
	FRotator TargetRotation = DirectionToTarget.Rotation();
	TargetRotation.Pitch = FMath::ClampAngle(TargetRotation.Pitch, -20.f, 30.f);

	FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, RotationSpeed);

	ControlledEnemy->SetActorRotation(NewRotation);


	FVector EnemyLocation = ControlledEnemy->GetMesh()->GetComponentLocation();
	float Distance = FVector::Dist(EnemyLocation, TargetLocation);

	if (Distance < 20.f && TargetActor == nullptr)
	{
		BB->SetValueAsBool(IsChasingKey.SelectedKeyName, false);

		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}
}