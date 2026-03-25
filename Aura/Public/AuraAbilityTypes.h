#pragma once

#include "GameplayEffectTypes.h"
#include "AuraAbilityTypes.generated.h"


/*
* To subclass the GameplayEffectContext:

	Subclass FGameplayEffectContext
	Override FGameplayEffectContext::GetScriptStruct()
	Override FGameplayEffectContext::Duplicate()
	Override FGameplayEffectContext::NetSerialize() if your new data needs to be replicated
	Implement TStructOpsTypeTraits for your subclass, like the parent struct FGameplayEffectContext has
	Override AllocGameplayEffectContext() in your AbilitySystemGlobals class to return a new object of your subclass
*/

USTRUCT(BlueprintType)
struct FAuraGameplayEffectContext :public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	bool IsCriticalHit()const { return bIsCriticalHit; }
	bool IsBlockedHit()const { return bIsBlockedHit; }

	void SetIsCriticalHit(bool bInIsCriticalHit) { bIsCriticalHit = bInIsCriticalHit; }
	void SetIsBlockedHit(bool bInIsBlockedHit) { bIsBlockedHit = bInIsBlockedHit; }

	/** Returns the actual struct used for serialization, subclasses must override this! */
	virtual UScriptStruct* GetScriptStruct() const
	{
		return FGameplayEffectContext::StaticStruct();
	}
	/** Custom serialization, subclasses must override this */
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);

	/** Creates a copy of this context, used to duplicate for later modifications */
	virtual FAuraGameplayEffectContext* Duplicate() const
	{
		FAuraGameplayEffectContext* NewContext = new FAuraGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

protected:
	UPROPERTY()
	bool bIsCriticalHit = false;
	UPROPERTY()
	bool bIsBlockedHit = false;
};

template<>
struct TStructOpsTypeTraits< FAuraGameplayEffectContext > : public TStructOpsTypeTraitsBase2< FAuraGameplayEffectContext >
{
	enum
	{
		// struct has a NetSerialize function for serializing its state to an FArchive used for network replication.
		WithNetSerializer = true,
		//struct can be copied via its copy assignment operator.
		WithCopy = true		// Necessary so that TSharedPtr<FHitResult> Data is copied around
	};
};