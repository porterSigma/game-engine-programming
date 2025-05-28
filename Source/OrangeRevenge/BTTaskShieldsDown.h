// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BossAiController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskShieldsDown.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UBTTaskShieldsDown : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
    UBTTaskShieldsDown();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector ActorShield;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
    USoundBase* ShieldsDownSound = nullptr;
};
