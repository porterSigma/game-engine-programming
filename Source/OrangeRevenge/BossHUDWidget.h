// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BossHUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UBossHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealth(int32 CurrentHealth);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateHealthUI(int32 Health);
};
