// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/WarriorCharacterBase.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "AbilitySystem/Attributes/WarriorAttributeSet.h"
#include "Components/WarriorCombatComponent.h"

AWarriorCharacterBase::AWarriorCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	// Give every character a combat component.
	CombatComponent = CreateDefaultSubobject<UWarriorCombatComponent>(TEXT("CombatComponent"));

	// Create GAS components (heroes will also initialise them in PlayerState, but
	// having them here keeps the interface consistent).
	AbilitySystemComponent = CreateDefaultSubobject<UWarriorAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AttributeSet           = CreateDefaultSubobject<UWarriorAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AWarriorCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

APawn* AWarriorCharacterBase::GetCombatPawn()
{
	return this;
}

void AWarriorCharacterBase::HandleHitReact_Implementation(AActor* HitInstigator)
{
	// Default: nothing. Override in Blueprint or subclass.
}

bool AWarriorCharacterBase::IsAlive_Implementation() const
{
	return AttributeSet && AttributeSet->GetHealth() > 0.f;
}

void AWarriorCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}
