// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OrangeRevengeCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BossHUDWidget.h"
#include "Boss.generated.h"

UCLASS()
class ORANGEREVENGE_API ABoss : public ACharacter
{
	GENERATED_BODY()

public:
	ABoss();

protected:
	virtual void BeginPlay() override;

public:	
	UFUNCTION()
	void DecreaseHealth();

	UFUNCTION(BlueprintCallable, Category = "Collision")
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(BlueprintReadOnly, Category = "Life")
	int32 Health = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* DamageTook = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UBossHUDWidget> BossHUDClass;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UBossHUDWidget* BossHUDWidgetInstance = nullptr;

	UFUNCTION(BlueprintImplementableEvent)
	void ActivateWinWidget();

private:
	UBlackboardComponent* BB = nullptr;

	int Phase = 1;
};
