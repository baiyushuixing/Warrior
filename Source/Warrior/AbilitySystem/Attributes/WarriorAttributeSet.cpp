// Copyright Epic Games, Inc. All Rights Reserved.

#include "AbilitySystem/Attributes/WarriorAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"

UWarriorAttributeSet::UWarriorAttributeSet()
{
	InitCurrentHealth(100.f);
	InitMaxHealth(100.f);
	InitCurrentStamina(100.f);
	InitMaxStamina(100.f);
	InitCurrentResolve(0.f);
	InitMaxResolve(100.f);
}

void UWarriorAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, CurrentHealth,   COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, MaxHealth,       COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, CurrentStamina,  COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, MaxStamina,      COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, CurrentResolve,  COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UWarriorAttributeSet, MaxResolve,      COND_None, REPNOTIFY_Always);
}

void UWarriorAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		SetCurrentHealth(FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth()));
	}
	else if (Data.EvaluatedData.Attribute == GetCurrentStaminaAttribute())
	{
		SetCurrentStamina(FMath::Clamp(GetCurrentStamina(), 0.f, GetMaxStamina()));
	}
	else if (Data.EvaluatedData.Attribute == GetCurrentResolveAttribute())
	{
		SetCurrentResolve(FMath::Clamp(GetCurrentResolve(), 0.f, GetMaxResolve()));
	}
}

// ── OnRep stubs (required for DOREPLIFETIME_CONDITION_NOTIFY) ─────────────────

void UWarriorAttributeSet::OnRep_CurrentHealth(const FGameplayAttributeData& OldCurrentHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, CurrentHealth, OldCurrentHealth);
}

void UWarriorAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, MaxHealth, OldMaxHealth);
}

void UWarriorAttributeSet::OnRep_CurrentStamina(const FGameplayAttributeData& OldCurrentStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, CurrentStamina, OldCurrentStamina);
}

void UWarriorAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, MaxStamina, OldMaxStamina);
}

void UWarriorAttributeSet::OnRep_CurrentResolve(const FGameplayAttributeData& OldCurrentResolve)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, CurrentResolve, OldCurrentResolve);
}

void UWarriorAttributeSet::OnRep_MaxResolve(const FGameplayAttributeData& OldMaxResolve)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWarriorAttributeSet, MaxResolve, OldMaxResolve);
}
