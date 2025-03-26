// Copyright Epic Games, Inc. All Rights Reserved.

#include "OrangeRevengeGameMode.h"
#include "OrangeRevengeCharacter.h"
#include "UObject/ConstructorHelpers.h"

AOrangeRevengeGameMode::AOrangeRevengeGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
