// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BossAiController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskShieldsUp.generated.h"


UCLASS()
class ORANGEREVENGE_API UBTTaskShieldsUp : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskShieldsUp();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NudeMemory) override;

private:
	EBTNodeResult::Type ShieldsUp();

	UWorld* World = nullptr;

	ABoss* ControlledBoss = nullptr;

	UBlackboardComponent* BB = nullptr;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ActorShield;

public:
	UPROPERTY(EditAnywhere, Category = "BossPhase")
	TSubclassOf<AActor> ShieldClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* ShieldsUpSound = nullptr;
};
