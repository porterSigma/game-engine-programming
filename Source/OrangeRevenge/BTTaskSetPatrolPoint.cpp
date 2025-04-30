// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskSetPatrolPoint.h"

UBTTaskSetPatrolPoint::UBTTaskSetPatrolPoint()
{
	NodeName = TEXT("Set Next Patrol Point");
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskSetPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    AEnemy* ControlledEnemy = Cast<AEnemy>(AICon->GetPawn());

    if (!ControlledEnemy || !ControlledEnemy->PatrolPath || ControlledEnemy->PatrolPath->PatrolPoints.Num() < 2) return EBTNodeResult::Failed;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    APatrolPoint* TargetPoint = Cast<APatrolPoint>(BB->GetValueAsObject(TargetPointKey.SelectedKeyName));

    if (!TargetPoint)
    {
        TargetPoint = ControlledEnemy->PatrolPath->PatrolPoints[0];
    }
    else
    {
        float Dist = FVector::Dist(ControlledEnemy->GetActorLocation(), TargetPoint->GetActorLocation());

        if (Dist < 5.f)
        {
            TargetPoint = ControlledEnemy->PatrolPath->GetNextPoint(TargetPoint);
        }
    }

    BB->SetValueAsObject(TargetPointKey.SelectedKeyName, TargetPoint);

    return EBTNodeResult::Succeeded;
    
}