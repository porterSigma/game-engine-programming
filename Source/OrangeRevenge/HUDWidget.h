// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class ORANGEREVENGE_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealth(int32 CurrentHealth);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateHealthUI(int32 Health);

	UFUNCTION(BlueprintCallable)
	void UpdateSlice(int32 SlicesCollected);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateSliceUI(int32 Slice);
};
