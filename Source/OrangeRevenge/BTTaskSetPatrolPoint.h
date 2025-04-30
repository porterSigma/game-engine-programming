// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyAIController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BTTaskSetPatrolPoint.generated.h"

UCLASS()
class ORANGEREVENGE_API UBTTaskSetPatrolPoint : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskSetPatrolPoint();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetPointKey;
};
