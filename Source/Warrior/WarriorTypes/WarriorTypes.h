// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WarriorTypes.generated.h"

/** Stance / combat state the character is currently in. */
UENUM(BlueprintType)
enum class EWarriorCombatState : uint8
{
	Idle         UMETA(DisplayName = "Idle"),
	Attacking    UMETA(DisplayName = "Attacking"),
	Parrying     UMETA(DisplayName = "Parrying"),
	Dodging      UMETA(DisplayName = "Dodging"),
	Staggered    UMETA(DisplayName = "Staggered"),
	Dead         UMETA(DisplayName = "Dead"),
};

/** Type of hit reaction the target should play. */
UENUM(BlueprintType)
enum class EWarriorHitReactDirection : uint8
{
	Front  UMETA(DisplayName = "Front"),
	Back   UMETA(DisplayName = "Back"),
	Left   UMETA(DisplayName = "Left"),
	Right  UMETA(DisplayName = "Right"),
};

/** Payload carried by gameplay events between the combat component and abilities. */
USTRUCT(BlueprintType)
struct FWarriorCombatInfo
{
	GENERATED_BODY()

	/** Socket / bone name on the weapon where the hit-trace starts. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName WeaponStartSocket = NAME_None;

	/** Socket / bone name on the weapon where the hit-trace ends. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName WeaponEndSocket = NAME_None;

	/** Base damage multiplier for this combo hit. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.1", UIMin = "0.1"))
	float DamageMultiplier = 1.0f;
};
