// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayAbilities/Public/AbilitySystemInterface.h"
#include "Interaction/CombatInterface.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "AuraCharacterBase.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
class UAnimMontage;
class UNiagaraSystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMinionDestroy);

UCLASS(Abstract)
class AURA_API AAuraCharacterBase : public ACharacter,public IAbilitySystemInterface,public ICombatInterface
{
	GENERATED_BODY()

public:
	AAuraCharacterBase();
	/*IAbilitySystemInterface*/
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/*IAbilitySystemInterface*/

	UAttributeSet* GetAttributeSet()const { return AttributeSet; };

	/*ICombatInterface*/
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& CombatSocketTag) override;
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;
	virtual void Die() override;
	virtual bool IsDead_Implementation()const override;
	virtual AActor* GetAvatar_Implementation() override;
	virtual TArray<FTaggedMontage> GetAttackMonatges_Implementation()override;
	virtual UNiagaraSystem* GetBloodyEffect_Implementation() override{ return BloodyEffect; }
	virtual FTaggedMontage GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag) override;
	virtual int32 GetMinionCount_Implementation()override { return MinionCount; };
	virtual void IncrementMinionCount_Implementation(int32 Amount)override { MinionCount += Amount; };
	virtual ECharacterClass GetCharacterClass_Implementation()override { return CharacterClass; };
	/*ICombatInterface*/

	/*
	* 多播 RPC 可以从服务器调用，然后在服务器和当前连接的所有客户端上执行。
	*/
	UFUNCTION(NetMulticast, Reliable)
	virtual void MulticastHandleDeath();

	UPROPERTY(BlueprintAssignable)
	FOnMinionDestroy OnMinionDestroy;

protected:
	virtual void BeginPlay() override;

	//初始化ASC的Actor设置
	virtual void InitAbilityActorInfo();

	//用TObjectPTR包装UClass裸指针
	/*
	* TObjectPtr<>使用建议
		对于需要进行访问追踪的UPROPERTY成员变量，可以使用TObjectPtr<T>替换裸指针；对于函数参数、局部指针变量等，则建议使用UObject*裸指针。
		在进行容器Find时、反射访问变量时，捕获类型应与变量声明的类型保持一致，不宜混用TObjectPtr<T>*和T**。
		注册的Hook函数由于访问频次通常会很高，应保证在大多数情况下的低开销。
	*/
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Combat")
	TObjectPtr<USkeletalMeshComponent> Weapon;

	UPROPERTY(EditAnywhere, Category = "Combat")	 //武器尖端的Socket名字
	TMap<FGameplayTag, FName> WeaponTipSocketNames;

	/*
	* ASC AS组件仅在Eneny中创建；玩家角色类中不创建，玩家角色的组件放置在PlayerState中
	*/
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

	/*
	*使用GE的方式初始化Attribute
	*/
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultPrimaryAttributes; 

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultSecondaryAttributes; 

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultVitalAttributes; 

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultResitanceAttributes; 

	void ApplyGEToSelf(TSubclassOf<UGameplayEffect>GEClass, float Level);
	virtual void InitializeDefaultAttributes();

	void AddCharacterAbilities();

	/*Dissolve Effect*/
	void Dissolve();

	UFUNCTION(BlueprintImplementableEvent)
	void StartDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	UFUNCTION(BlueprintImplementableEvent)
	void StartWeaponDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UMaterialInstance> DissolveMaterialInstance;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UMaterialInstance> WeaponDissolveMaterialInstance;

	bool bDead = false;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<USoundBase> DeathSound;

	/*Minions*/
	int32 MinionCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Default")
	ECharacterClass CharacterClass = ECharacterClass::Warrior;

private:
	UPROPERTY(EditAnywhere, Category = "Character Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditAnywhere, Category = "Character Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbilities;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;

	UPROPERTY(EditDefaultsOnly,Category="Combat")
	TObjectPtr<UNiagaraSystem> BloodyEffect;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<FTaggedMontage> AttackMontages;
};
