// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskShoot.h"
#include "Kismet/GameplayStatics.h"

UBTTaskShoot::UBTTaskShoot()
{
    NodeName = TEXT("Shoot");
    bNotifyTick = true;
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTaskShoot::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    ControlledBoss = Cast<ABoss>(AICon->GetPawn());
    if (!ControlledBoss) return EBTNodeResult::Failed;

    World = AICon->GetWorld();
    if (!World) return EBTNodeResult::Failed;

    BB = AICon->GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    TargetActor = Cast<ACharacter>(BB->GetValueAsObject(CharacterRef.SelectedKeyName));
    if (!TargetActor) return EBTNodeResult::Failed;

    float DelayTime = BB->GetValueAsFloat(DelayTimeKey.SelectedKeyName);
    if (DelayTime <= 0.f) DelayTime = 5.f;

    World->GetTimerManager().SetTimer(DestroyTimerHandle, this, &UBTTaskShoot::StopShooting, DelayTime, false);

    World->GetTimerManager().SetTimer(ShootTimerHandle, this, &UBTTaskShoot::SpawnProjectile, ShootInterval, true);

    return EBTNodeResult::InProgress;
}

void UBTTaskShoot::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    OwnerComponent = &OwnerComp;

    if (!ControlledBoss || !TargetActor) return;

    FVector PlayerLocation = TargetActor->GetActorLocation();
    FVector PlayerVelocity = TargetActor->GetVelocity();

    float PredictionTime = 0.8f;
    FVector FutureLocation = PlayerLocation + PlayerVelocity * PredictionTime;

    FVector Direction = FutureLocation - ControlledBoss->GetActorLocation();
    FRotator TargetRotation = Direction.Rotation();
    FRotator CurrentRotation = ControlledBoss->GetActorRotation();

    float InterpSpeed = 2.f;
    FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, InterpSpeed);

    ControlledBoss->SetActorRotation(NewRotation);
}

void UBTTaskShoot::StopShooting()
{
    if (World)
    {
        World->GetTimerManager().ClearTimer(ShootTimerHandle);
        World->GetTimerManager().ClearTimer(DestroyTimerHandle);
    }

    if(OwnerComponent)FinishLatentTask(*OwnerComponent, EBTNodeResult::Succeeded);
}

void UBTTaskShoot::SpawnProjectile()
{
    if (!ProjectileClass || !ControlledBoss || !World) return;

    FVector SpawnLocation = ControlledBoss->GetActorLocation() + FVector(0.f, 0.f, -10.f) + ControlledBoss->GetActorForwardVector() * 250.f;
    FRotator SpawnRotation = ControlledBoss->GetActorRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = ControlledBoss;

    World->SpawnActor<AActor>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (ShootLaser)
    {
        UGameplayStatics::PlaySound2D(GetWorld(), ShootLaser);
    }
}