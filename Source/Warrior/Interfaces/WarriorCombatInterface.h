// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WarriorCombatInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UWarriorCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Implemented by any actor that participates in the combat system
 * (heroes, enemies, interactive objects that can be hit).
 */
class WARRIOR_API IWarriorCombatInterface
{
	GENERATED_BODY()

public:
	/** Returns the pawn that owns this interface — used by the combat component. */
	virtual APawn* GetCombatPawn() = 0;

	/** Called by the combat component when a hit is confirmed on this actor. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Warrior|Combat")
	void HandleHitReact(AActor* HitInstigator);

	/** Returns true if this actor can currently be hit (alive, not invulnerable). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Warrior|Combat")
	bool IsAlive() const;
};
