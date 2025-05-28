// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskLaserActivation.h"
#include "TimerManager.h"

UBTTaskLaserActivation::UBTTaskLaserActivation()
{
	NodeName = TEXT("Laser Activation");
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskLaserActivation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	ControlledBoss = Cast<ABoss>(AICon->GetPawn());
	if (!ControlledBoss) return EBTNodeResult::Failed;

	BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return EBTNodeResult::Failed;

	World = ControlledBoss->GetWorld();
	if (!World) return EBTNodeResult::Failed;

	OwnerComponent = &OwnerComp;

	if (LaserClass)
	{
		FVector SpawnLocation = ControlledBoss->GetActorLocation();
		FRotator SpawnRotation = FRotator(0.f, 0.f, 0.f);

		SpawnedLaser = World->SpawnActor<AActor>(LaserClass, SpawnLocation, SpawnRotation);
	}

	float DelayTime = BB->GetValueAsFloat(DelayTimeKey.SelectedKeyName);
	if (DelayTime <= 0.f)
	{
		DelayTime = 5.f;
	}

	World->GetTimerManager().SetTimer(DestroyTimerHandle, this, &UBTTaskLaserActivation::DestroyLaser, DelayTime, false);

	return EBTNodeResult::InProgress;
}

void UBTTaskLaserActivation::DestroyLaser()
{
	if (SpawnedLaser)
	{
		SpawnedLaser->Destroy();
	}

	if (OwnerComponent)
	{
		FinishLatentTask(*OwnerComponent, EBTNodeResult::Succeeded);
	}
}