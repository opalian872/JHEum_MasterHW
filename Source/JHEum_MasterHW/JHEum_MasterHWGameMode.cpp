// Copyright Epic Games, Inc. All Rights Reserved.

#include "JHEum_MasterHWGameMode.h"
#include "JHEum_MasterHWCharacter.h"
#include "UObject/ConstructorHelpers.h"

AJHEum_MasterHWGameMode::AJHEum_MasterHWGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
