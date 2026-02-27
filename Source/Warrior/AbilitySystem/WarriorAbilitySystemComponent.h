// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "WarriorAbilitySystemComponent.generated.h"

/**
 * Custom Ability System Component for the Warrior project.
 *
 * Thin subclass of UAbilitySystemComponent — extend here to add
 * Warrior-specific ability activation helpers, replication overrides, or
 * input-binding utilities as the project grows.
 */
UCLASS()
class WARRIOR_API UWarriorAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UWarriorAbilitySystemComponent();
};
