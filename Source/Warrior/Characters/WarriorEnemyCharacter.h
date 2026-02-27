// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/WarriorCharacterBase.h"
#include "WarriorEnemyCharacter.generated.h"

class UBehaviorTree;

/**
 * Base class for all AI-driven enemies.
 *
 * Each enemy owns its own GAS component and Attribute Set (set up by the base
 * class constructor).  The AI Controller references the BehaviorTree asset
 * assigned here to drive patrol, detection, attack, and retreat phases.
 */
UCLASS()
class WARRIOR_API AWarriorEnemyCharacter : public AWarriorCharacterBase
{
	GENERATED_BODY()

public:
	AWarriorEnemyCharacter();

	/** Returns the behavior tree this enemy should run. */
	UFUNCTION(BlueprintPure, Category = "Warrior|AI")
	UBehaviorTree* GetBehaviorTree() const { return BehaviorTree; }

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	/** Behavior tree asset — assign in the Blueprint subclass. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Warrior|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;
};
