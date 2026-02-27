// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/WarriorEnemyCharacter.h"

AWarriorEnemyCharacter::AWarriorEnemyCharacter()
{
	// AI controllers are auto-spawned; nothing special required here.
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AWarriorEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AWarriorEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}
