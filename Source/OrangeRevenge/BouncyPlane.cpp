// Fill out your copyright notice in the Description page of Project Settings.


#include "BouncyPlane.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "CustomCharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABouncyPlane::ABouncyPlane()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMesh"));
	RootComponent = PlaneMesh;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);

	PlaneMesh->OnComponentHit.AddDynamic(this, &ABouncyPlane::OnHit);
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ABouncyPlane::OnTriggerEnter);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ABouncyPlane::OnTriggerExit);

	JumpMultiplier = 0.0f;
	BaseJumpZVelocity = 0.0f;
	LastCharacterVelocity = FVector(0.0f, 0.0f, 0.0f);
}

// Called when the game starts or when spawned
void ABouncyPlane::BeginPlay()
{
	Super::BeginPlay();
}

void ABouncyPlane::OnHit(
	UPrimitiveComponent* MyComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit
)
{
	if (OtherActor)
	{
		ACharacter* Character = Cast<ACharacter>(OtherActor);
		UCustomCharacterMovementComponent* CustomMovementComp = Cast<UCustomCharacterMovementComponent>(OtherActor->FindComponentByClass<UCustomCharacterMovementComponent>());

		if (CustomMovementComp && Character)
		{
			//Bouncing: LastValidvelocity is the character velocity before being reset on the z-axis
			FVector ImpactVelocity = CustomMovementComp->LastValidVelocity;
			//Bouncing: NormalSpeed is the ImpactVelocity parallel component to the normal of the plane
			float NormalSpeed = FVector::DotProduct(ImpactVelocity, -Hit.Normal);

			//Bouncing: BouncingImpulse is the FVector set to zero exept for the parallel component to the normal of the plane that is set to NormalSpeed * BounceMultiplier
			FVector BouncingImpulse = ImpactVelocity - 2 * NormalSpeed * -Hit.Normal;
			UE_LOG(LogTemp, Warning, TEXT("BouncingImpulse: %s"), *BouncingImpulse.ToString());
			UE_LOG(LogTemp, Warning, TEXT("MaxWalkSpeed: %f"), CustomMovementComp->MaxWalkSpeed);
			Character->LaunchCharacter(BouncingImpulse, false, false);

			if (Bounce)
			{
				UGameplayStatics::PlaySound2D(GetWorld(), Bounce);
			}
		}
	}
}

void ABouncyPlane::OnTriggerEnter(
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
			//Jumping: takes the velocity of the character when moving on the BouncyPlane
			LastCharacterVelocity = CustomMovementComp->Velocity;

			//Jumping: compute the JumpMultiplier getting the ForwardSpeed and edit the JumpZVelocity with the new value
			float ForwardSpeed = FVector::DotProduct(LastCharacterVelocity, CustomMovementComp->GetForwardVector());
			JumpMultiplier = FMath::Clamp(FMath::Abs(ForwardSpeed / (CustomMovementComp->OriginalMaxWalkSpeed + 10.0f)), 1.0f, 2.0f);

			CustomMovementComp->JumpZVelocity *= JumpMultiplier;
		}
	}
}

void ABouncyPlane::OnTriggerExit(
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
			//Jumping: restore the BaseJumpZVelocity when the character exit the BouncyPlatform
			CustomMovementComp->JumpZVelocity = CustomMovementComp->OriginalJumpZVelocity;
		}
	}
}