// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Enemy.h"
#include "EnemyAIController.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	class UBehaviorTree* EnemyBehaviorTree = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	class UBlackboardData* EnemyBlackboard = nullptr;

private:
	UBlackboardComponent* EnemyBlackboardComp = nullptr;

	UPROPERTY()
	AEnemy* ControlledEnemy = nullptr;

	APatrolPath* PatrolPath = nullptr;
};
