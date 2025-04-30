// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatrolPoint.h"
#include "PatrolPath.generated.h"

UCLASS()
class ORANGEREVENGE_API APatrolPath : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APatrolPath();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	TArray<APatrolPoint*> PatrolPoints;

	APatrolPoint* GetNextPoint(APatrolPoint* CurrentPoint) const;
};
