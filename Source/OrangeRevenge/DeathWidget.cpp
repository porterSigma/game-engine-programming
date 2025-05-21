// Fill out your copyright notice in the Description page of Project Settings.


#include "DeathWidget.h"
#include "OrangeRevengeCharacter.h"

void UDeathWidget::SetIsFallingDeath(bool bFalling)
{
    bIsFallingDeath = bFalling;
}

void UDeathWidget::Respawn()
{
    if (!OwnerCharacter) return;

    if (bIsFallingDeath)
    {
        OwnerCharacter->RespawnFromFall();
    }
    else
    {
        OwnerCharacter->RestartGameFromDeath();
    }
}