// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDWidget.h"

void UHUDWidget::UpdateHealth(int32 CurrentHealth)
{
	UpdateHealthUI(CurrentHealth);
}

void UHUDWidget::UpdateSlice(int32 SlicesCollected)
{
	UpdateSliceUI(SlicesCollected%5);
}