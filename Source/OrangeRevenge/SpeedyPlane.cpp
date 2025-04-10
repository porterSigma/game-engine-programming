// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeedyPlane.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "CustomCharacterMovementComponent.h"

// Sets default values
ASpeedyPlane::ASpeedyPlane()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMesh"));
	RootComponent = PlaneMesh;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ASpeedyPlane::OnTriggerEnter);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ASpeedyPlane::OnTriggerExit);

	SpeedyMultiplier = 2.0f;
	AccelerationMultiplier = 2.5f;
}

// Called when the game starts or when spawned
void ASpeedyPlane::BeginPlay()
{
	Super::BeginPlay();
}

void ASpeedyPlane::OnTriggerEnter(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (Character)
	{
		UCustomCharacterMovementComponent* CustomMovementComp = Cast<UCustomCharacterMovementComponent>(OtherActor->FindComponentByClass<UCustomCharacterMovementComponent>());
		if (CustomMovementComp)
		{
			CustomMovementComp->MaxAcceleration = AccelerationMultiplier * CustomMovementComp->OriginalMaxAcceleration;
			CustomMovementComp->MaxWalkSpeed = SpeedyMultiplier * CustomMovementComp->OriginalMaxWalkSpeed;
		}
	}
}

void ASpeedyPlane::OnTriggerExit(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (Character)
	{
		UCustomCharacterMovementComponent* CustomMovementComp = Cast<UCustomCharacterMovementComponent>(OtherActor->FindComponentByClass<UCustomCharacterMovementComponent>());
		if (CustomMovementComp)
		{
			CustomMovementComp->StartRestoreSpeedTimer();
		}
	}
}