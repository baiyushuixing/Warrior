// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WarriorGameMode.generated.h"

/**
 * Default game mode for the Warrior project.
 * Assign Blueprint subclasses in Project Settings → Maps & Modes.
 */
UCLASS()
class WARRIOR_API AWarriorGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWarriorGameMode();
};
