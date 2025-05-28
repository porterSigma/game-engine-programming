// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BossAiController.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskShoot.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UBTTaskShoot : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskShoot();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NudeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	void StopShooting();

	void SpawnProjectile();

	UWorld* World = nullptr;

	ABoss* ControlledBoss = nullptr;

	ACharacter* TargetActor;

	UBlackboardComponent* BB = nullptr;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector DelayTimeKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CharacterRef;

	FTimerHandle DestroyTimerHandle;

	FTimerHandle ShootTimerHandle;

	float ShootInterval = 0.3f;

	UBehaviorTreeComponent* OwnerComponent = nullptr;

public:
	UPROPERTY(EditAnywhere, Category = "BossPhase")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* ShootLaser = nullptr;
};
