// Fill out your copyright notice in the Description page of Project Settings.


#include "PatrolPath.h"

// Sets default values
APatrolPath::APatrolPath()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

APatrolPoint* APatrolPath::GetNextPoint(APatrolPoint* CurrentPoint) const
{
	int Index = PatrolPoints.Find(CurrentPoint);
	if (PatrolPoints.Num() == 0)
	{
		return nullptr;
	}

	int NextIndex = (Index + 1) % PatrolPoints.Num();
	return PatrolPoints[NextIndex];
}