// Fill out your copyright notice in the Description page of Project Settings.


#include "Boss.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABoss::ABoss()
{
	GetCharacterMovement()->bUseRVOAvoidance = true;
}

// Called when the game starts or when spawned
void ABoss::BeginPlay()
{
	Super::BeginPlay();

	AAIController* AIController = Cast<AAIController>(GetController());
	if (AIController)
	{
		BB = AIController->GetBlackboardComponent();
		if (BB)
		{
			Phase = BB->GetValueAsInt("Phase");
		}
	}

	if (!BossHUDWidgetInstance && BossHUDClass)
	{
		BossHUDWidgetInstance = CreateWidget<UBossHUDWidget>(GetWorld()->GetFirstPlayerController(), BossHUDClass);
	}
}

void ABoss::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AOrangeRevengeCharacter* Character = Cast<AOrangeRevengeCharacter>(OtherActor);
	if (Character && OtherComp == Character->GetRootComponent())
	{
		FVector BossLocation = GetActorLocation();
		FVector CharacterLocation = Character->GetActorLocation();

		if (CharacterLocation.Z < (BossLocation.Z + 40.0f))
		{
			Character->DecreaseHealth();
			Character->LaunchCharacter(Character->GetCharacterMovement()->Velocity * (-2.f), true, true);
		}
		else
		{
			DecreaseHealth();
			Character->LaunchCharacter(FVector(-1000.f, 0.f, 500.f), true, true);
		}
	}
}

void ABoss::DecreaseHealth()
{
	if (DamageTook)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), DamageTook);
	}

	if (Health == 1)
	{
		ActivateWinWidget();
		Destroy();
	}
	else
	{
		Health--;
	}

	if (BossHUDWidgetInstance)
	{
		BossHUDWidgetInstance->UpdateHealth(Health);
	}

	Phase++;
	BB->SetValueAsInt("Phase", Phase);
}