// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathWidget.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UDeathWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetIsFallingDeath(bool bFalling);

	UFUNCTION(BlueprintCallable)
	void Respawn();

	UPROPERTY(BlueprintReadOnly)
	bool bIsFallingDeath;

	UPROPERTY()
	class AOrangeRevengeCharacter* OwnerCharacter;
};
