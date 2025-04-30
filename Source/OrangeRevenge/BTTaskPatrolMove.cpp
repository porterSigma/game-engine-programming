// Fill out your copyright notice in the Description page of Project Settings.

#include "BTTaskPatrolMove.h"

UBTTaskPatrolMove::UBTTaskPatrolMove()
{
    NodeName = TEXT("Patrol Movement");
    bNotifyTick = true;
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskPatrolMove::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    ControlledEnemy = Cast<AEnemy>(AICon->GetPawn());

    if (!ControlledEnemy || !ControlledEnemy->PatrolPath || ControlledEnemy->PatrolPath->PatrolPoints.Num() < 2) return EBTNodeResult::Failed;

    BB = OwnerComp.GetBlackboardComponent();
    TargetPoint = Cast<APatrolPoint>(BB->GetValueAsObject(TargetPointKey.SelectedKeyName));

    Start = ControlledEnemy->GetMesh()->GetComponentLocation();
    End = TargetPoint->GetActorLocation();

    return EBTNodeResult::InProgress;
}

void UBTTaskPatrolMove::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    if (!ControlledEnemy || !TargetPoint) return;

    if (BB->GetValueAsBool(IsChasingKey.SelectedKeyName))
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }

    if (BB->GetValueAsBool(IsPatrollingKey.SelectedKeyName))
    {
        FVector CurrentLocation = ControlledEnemy->GetActorLocation();
        float Dist = FVector::Dist(CurrentLocation, End);

        if (Dist < 5.f)
        {
            if (TargetPoint->bIsLinear)
            {
                ControlledEnemy->SetActorLocation(End);
            }
            FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
            return;
        }

        float Speed = ControlledEnemy->GetCharacterMovement()->MaxWalkSpeed;

        if (TargetPoint->bIsLinear)
        {
            Direction = (End - CurrentLocation).GetSafeNormal();
            NewLocation = CurrentLocation + Direction * Speed * DeltaSeconds;
        }
        else
        {
            FVector Center = (Start + End) * 0.5f;
            float Radius = FVector::Dist(Start, End) / 2.f;

            float AngleDelta = (Speed * DeltaSeconds) / Radius;

            FVector LocalPos = CurrentLocation - Center;
            float Angle = FMath::Atan2(LocalPos.Y, LocalPos.X);

            Angle += AngleDelta;

            NewLocation = Center + Radius * FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f);
            Direction = NewLocation - CurrentLocation;
        }

        ControlledEnemy->SetActorLocation(NewLocation);

        FRotator NewRotation = FRotator(0.f, Direction.Rotation().Yaw, 0.f);
        ControlledEnemy->SetActorRotation(NewRotation);
    }
    else
    {
        AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetRotationKey.SelectedKeyName));

        if (!TargetActor)
        {
            FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
            return;
        }

        FVector TargetLocation = TargetActor->GetActorLocation();
        FVector EnemyLocation = ControlledEnemy->GetActorLocation();

        FVector DirectionToTarget = (TargetLocation - EnemyLocation);
        DirectionToTarget.Z = 0.f;
        DirectionToTarget.Normalize();

        if (!DirectionToTarget.IsNearlyZero())
        {
            FRotator CurrentRotation = ControlledEnemy->GetActorRotation();
            FRotator TargetRotation = DirectionToTarget.Rotation();

            FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, RotationSpeed);

            ControlledEnemy->SetActorRotation(NewRotation);
        }
    }
}