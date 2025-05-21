// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskShieldsDown.h"

UBTTaskShieldsDown::UBTTaskShieldsDown()
{
    NodeName = TEXT("Shields Down");
    bNotifyTick = false;
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskShieldsDown::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    UObject* ShieldObject = BB->GetValueAsObject(ActorShield.SelectedKeyName);
    AActor* ShieldActor = Cast<AActor>(ShieldObject);

    if (ShieldActor)
    {
        ShieldActor->Destroy();
        BB->ClearValue(ActorShield.SelectedKeyName);
        return EBTNodeResult::Succeeded;
    }
    return EBTNodeResult::Failed;
}