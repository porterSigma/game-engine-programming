// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyAIController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "BTTaskChaseMove.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UBTTaskChaseMove : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTaskChaseMove();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	class AEnemy* ControlledEnemy;
	class UBlackboardComponent* BB;
	class AActor* TargetActor;
	class AActor* TargetPoint;

	FVector TargetLocation = FVector(0, 0, 0);

	float OriginalMaxWalkSpeed;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetPointKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector IsChasingKey;

	UPROPERTY(EditAnywhere, Category = "Chase")
	float ChaseSpeedMultiplier = 1.5f;

	float RotationSpeed = 10.f;

	FVector DirectionToTarget;

	bool bIsStartingChasing = true;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* EnemyChaseSFX = nullptr;
};
