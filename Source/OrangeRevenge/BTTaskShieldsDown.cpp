// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskShieldsDown.h"
#include "Kismet/GameplayStatics.h"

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

    ABoss* Boss = Cast<ABoss>(OwnerComp.GetAIOwner()->GetPawn());
    if (!Boss) return EBTNodeResult::Failed;

    if (Boss->BossHUDWidgetInstance && !Boss->BossHUDWidgetInstance->IsInViewport())
    {
        Boss->BossHUDWidgetInstance->AddToViewport();
        Boss->BossHUDWidgetInstance->UpdateHealth(Boss->Health);
    }

    if (ShieldActor)
    {
        ShieldActor->Destroy();
        BB->ClearValue(ActorShield.SelectedKeyName);

        if (ShieldsDownSound)
        {
            UGameplayStatics::PlaySound2D(GetWorld(), ShieldsDownSound);
        }

        return EBTNodeResult::Succeeded;
    }
    return EBTNodeResult::Failed;
}