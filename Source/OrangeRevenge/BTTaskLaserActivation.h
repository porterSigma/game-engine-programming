// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BossAiController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskLaserActivation.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UBTTaskLaserActivation : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTaskLaserActivation();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector DelayTimeKey;

	AActor* SpawnedLaser = nullptr;

	UWorld* World = nullptr;

	ABoss* ControlledBoss = nullptr;

	UBlackboardComponent* BB = nullptr;

	FTimerHandle DestroyTimerHandle;

	UBehaviorTreeComponent* OwnerComponent = nullptr;

	void DestroyLaser();

public:
	UPROPERTY(EditAnywhere, Category = "BossPhase")
	TSubclassOf<AActor> LaserClass;
};
