// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"

AEnemyAIController::AEnemyAIController()
{
	EnemyBlackboardComp = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyAIController::OnPossess(APawn * InPawn)
{
	Super::OnPossess(InPawn);

	ControlledEnemy = Cast<AEnemy>(InPawn);

	if (UseBlackboard(EnemyBlackboard, EnemyBlackboardComp))
	{
		if (EnemyBlackboardComp && ControlledEnemy)
		{
			EnemyBlackboardComp->SetValueAsBool("bIsPatrolling", true);
			PatrolPath = ControlledEnemy->PatrolPath;

			if (PatrolPath && PatrolPath->PatrolPoints.Num() > 0)
			{
				EnemyBlackboardComp->SetValueAsObject("PatrolPath", PatrolPath);
			}
		}
		RunBehaviorTree(EnemyBehaviorTree);
	}
}