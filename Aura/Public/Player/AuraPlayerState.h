// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "GameplayAbilities/Public/AbilitySystemInterface.h"
#include "AbilitySystem/Data/LevelupInfo.h"
#include "AuraPlayerState.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPlayerStatChanged, int32);

class UAbilitySystemComponent;
class UAttributeSet;

UCLASS()
class AURA_API AAuraPlayerState : public APlayerState,public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	AAuraPlayerState();
	/**Ability SystemInterface*/
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	/**Ability SystemInterface*/

	UAttributeSet* GetAttributeSet()const { return AttributeSet; };

	/**Player State*/
	virtual void GetLifetimeReplicatedProps( TArray< FLifetimeProperty > & OutLifetimeProps ) const override;
	/**Player State*/

	FORCEINLINE int32 GetPlayerLevel() { return Level; }
	FORCEINLINE int32 GetXP() { return XP; }
	FORCEINLINE int32 GetAttributesPoints() { return AttributePoints; }
	FORCEINLINE int32 GetSpellPoints() { return SpellPoints; }

	void SetXP(int32 InXP);
	void AddToXP(int32 InXP);

	void SetLevel(int32 InLevel);
	void AddToLevel(int32 InLevel);

	int32 FindLevelForXP(int32 InXP);

	void SetAttributePoints(int32 InPoints);
	void SetSpellPoints(int32 InPoints);
	void AddToAttributesPoints(int32 InPoints);
	void AddToSpellPoints(int32 InPoints);

	FOnPlayerStatChanged OnXPChangedDelegate;
	FOnPlayerStatChanged OnLevelChangedDelegate;
	FOnPlayerStatChanged OnAttributesPointsChangedDelegate;
	FOnPlayerStatChanged OnSpellPointsChangedDelegate;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<ULevelupInfo> LevelUpInfo;
protected:
	//ASC AS组件仅在Eneny中创建；玩家角色类中不创建，玩家角色的组件放置在PlayerState中
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet>  AttributeSet;
	//变量改变时，在C++中，只有客户端的OnRep函数会被调用，服务器要想调用，需自己手动进行
	UPROPERTY(VisibleAnywhere,ReplicatedUsing = OnRep_XP)
	int32 XP = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_Level)
	int32 Level = 1;

	UPROPERTY(VisibleAnywhere,ReplicatedUsing = OnRep_AttributePoints)
	int32 AttributePoints = 0;

	UPROPERTY(VisibleAnywhere,ReplicatedUsing = OnRep_SpellPoints)
	int32 SpellPoints = 1;

	UFUNCTION()
	void OnRep_XP(int32 OldXP);

	UFUNCTION()
	void OnRep_AttributePoints(int32 OldAttributesPoints);

	UFUNCTION()
	void OnRep_SpellPoints(int32 OldSpellPoints);



	UFUNCTION()
	void OnRep_Level(int32 OldLevel);
};
