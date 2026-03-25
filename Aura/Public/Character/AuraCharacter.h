// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/AuraCharacterBase.h"
#include "Interaction/PlayerInterface.h"
#include "AuraCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UNiagaraComponent;

UCLASS()
class AURA_API AAuraCharacter : public AAuraCharacterBase,public IPlayerInterface
{
	GENERATED_BODY()

public:
	AAuraCharacter();

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState()override;

	/**Combat Interface*/
	virtual int32 GetPlayerLevel_Implementation() override;
	/**End Combat Interface*/

	/*Player Interface */
	virtual void AddToXP_Implementation(int32 InXP) override;
	virtual void LevelUp_Implementation()override;
	virtual int32 GetXP_Implementation()override;
	virtual int32 FindLevelForXP_Implementation(int32 InXP)override;
	virtual int32 GetAttributePointsReward_Implementation(int32 Level)override;
	virtual int32 GetSpellPointsReward_Implementation(int32 Level)override;
	virtual void AddToPlayerLevel_Implementation(int32 InPlayerLevel)override;
	virtual void AddToAttributePoints_Implementation(int InAttributePoints)override;
	virtual void AddToSpellPoints_Implementation(int InSpellPoints)override;
	/*End Player Interface */

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	TObjectPtr<UNiagaraComponent> LevelUpNiagaraComponent;
protected:
	virtual void BeginPlay()override;

private:
	/**GAS相关的初始化，调用AS的InitActorInfo、AS(HUD的初始化)*/
	virtual void InitAbilityActorInfo() override;
	/**GAS相关的初始化，ASC、AS(HUD的初始化)*/
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UFUNCTION(NetMulticast,Reliable)
	void MulticastLevelUpParticles()const;
};
