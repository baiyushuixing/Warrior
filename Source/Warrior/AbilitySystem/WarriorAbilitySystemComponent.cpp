// Copyright Epic Games, Inc. All Rights Reserved.

#include "AbilitySystem/WarriorAbilitySystemComponent.h"

UWarriorAbilitySystemComponent::UWarriorAbilitySystemComponent()
{
	// Server-authoritative replication.
	SetIsReplicatedByDefault(true);
}
