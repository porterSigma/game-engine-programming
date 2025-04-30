// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyAIController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BTTaskPatrolMove.generated.h"

UCLASS()
class ORANGEREVENGE_API UBTTaskPatrolMove : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskPatrolMove();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NudeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetPointKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector IsPatrollingKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector IsChasingKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetRotationKey;

	FVector Start;
	FVector End;

	AEnemy* ControlledEnemy = nullptr;
	APatrolPoint* TargetPoint = nullptr;

	UBlackboardComponent* BB = nullptr;

	FVector NewLocation;
	FVector Direction;

	float RotationSpeed = 10.f;
};
