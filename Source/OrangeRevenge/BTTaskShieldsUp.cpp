// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskShieldsUp.h"

UBTTaskShieldsUp::UBTTaskShieldsUp()
{
    NodeName = TEXT("Shields Up");
    bNotifyTick = false;
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskShieldsUp::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    ControlledBoss = Cast<ABoss>(AICon->GetPawn());
    if (!ControlledBoss) return EBTNodeResult::Failed;

    World = AICon->GetWorld();
    if (!World) return EBTNodeResult::Failed;

    BB = AICon->GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    return ShieldsUp();
}

EBTNodeResult::Type UBTTaskShieldsUp::ShieldsUp()
{
    if (ShieldClass)
    {
        FVector SpawnLocation = ControlledBoss->GetActorLocation() + FVector(0.f, 0.f, 20.f);
        FRotator SpawnRotation = ControlledBoss->GetActorRotation();

        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = ControlledBoss;

        AActor* SpawnedShield = World->SpawnActor<AActor>(ShieldClass, SpawnLocation, SpawnRotation, SpawnParams);

        BB->SetValueAsObject(ActorShield.SelectedKeyName, SpawnedShield);

        return EBTNodeResult::Succeeded;
    }
    else return EBTNodeResult::Failed;
}