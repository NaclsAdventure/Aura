// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/AuraInputConfig.h"
#include "InputAction.h"

const UInputAction* UAuraInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (auto& IA : AbilityInputActions)
	{
		if (IA.InputTag.MatchesTagExact(InputTag))
		{
			return IA.InputAction;
		}
	}

	if (bLogNotFound)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't find Info for InputTag [%s] on AbilityInputActions[%s]."),*InputTag.ToString(),*GetNameSafe(this) );
	}

	return nullptr;
}
