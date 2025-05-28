// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Boss.h"
#include "BossAIController.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API ABossAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	ABossAIController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	class UBehaviorTree* BossBehaviorTree = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	class UBlackboardData* BossBlackboard = nullptr;

private:
	UBlackboardComponent* BossBlackboardComp = nullptr;

	UPROPERTY()
	ABoss* ControlledBoss = nullptr;
};
