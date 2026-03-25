// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FEffectTags, const FGameplayTagContainer& /*AssetTags*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FAbilitiesGiven,UAuraAbilitySystemComponent* /*AuraASC*/);
DECLARE_DELEGATE_OneParam(FForEachAbility,const FGameplayAbilitySpec&);


UCLASS()
class AURA_API UAuraAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	//在初始化ASC后 即InitialActorInfo() 调用，绑定ASC相关委托
	void AbilityActorInfoSet();
	//委托变量，负责广播AssetTag给OverlayWidgetController
	FEffectTags EffectAssetTags;
	//给与初始能力后广播ASC给OverlayWidgetController,ASC用于获取GA的AbilityTag、InputTag
	FAbilitiesGiven AbilitiesGivenDelegate;
	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities);
	void AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbilities);
	bool bStartupAbilitiesGiven = false;

	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);//激活Tag对应的GA

	void ActivateAbilityByTag(const FGameplayTag& InputTag);
	//遍历所有可激活能力，通过FForEachAbility& Delegate广播 可激活能力的AbilitySpec
	void ForEachAbility(const FForEachAbility& Delegate);
	FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AblilitySpec);
	FGameplayTag GetInputTagFromSpec(const FGameplayAbilitySpec& AblilitySpec);

protected:
	virtual void OnRep_ActivateAbilities()override;

	//GE应用时，获取其的所有AssetTag，执行EffectAssetTags广播;申明为Reliable，保证他能到达客户端,实现时函数名后面要加_Implementation
	UFUNCTION(Client,Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveGEHandle);
};
