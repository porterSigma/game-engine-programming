// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "CustomCharacterMovementComponent.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMesh"));
	RootComponent = PlatformMesh;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AMovingPlatform::OnTriggerEnter);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &AMovingPlatform::OnTriggerExit);

	BeginLocation = FVector(0, 0, 0);
	TargetLocation = FVector(100, 100, 100);
	PlatformSpeed = 10.0f;
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	SetActorLocation(BeginLocation);
	SetActorTickEnabled(false);
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector CurrentLocation = GetActorLocation();
	FVector Destination = bShouldMoveToTarget ? TargetLocation : BeginLocation;

	FVector Direction = (Destination - CurrentLocation).GetSafeNormal();
	float Distance = FVector::Dist(CurrentLocation, Destination);

	if (Distance > 1.f)
	{
		FVector NewLocation = CurrentLocation + Direction * PlatformSpeed * DeltaTime;
		SetActorLocation(NewLocation);
	}
	else
	{
		SetActorTickEnabled(false);
	}
}

void AMovingPlatform::OnTriggerEnter(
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
		bShouldMoveToTarget = true;
		SetActorTickEnabled(true);
	}
}

void AMovingPlatform::OnTriggerExit(
	UPrimitiveComponent* OverlappedComp, 
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex)
{
	if (Cast<ACharacter>(OtherActor))
	{
		bShouldMoveToTarget = false;
		SetActorTickEnabled(true);
	}
}