// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Input/AuraInputConfig.h"
#include "GameplayTagContainer.h"
#include "AuraPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class IEnemyInterface;
class UAuraAbilitySystemComponent;
class USplineComponent;
class UDamageTextComponent;


UCLASS()
class AURA_API AAuraPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AAuraPlayerController();

	UFUNCTION(Client,Reliable)
	void ShowDamageNumber(float DamageAmount, ACharacter* TargetCharacter,bool bBlockedHit,bool bCriticalHit);//服务器上调用，只在造成伤害的控制器的所属的客户端上显示

protected:
	virtual void BeginPlay()override;
	virtual void SetupInputComponent()override;
	virtual void PlayerTick(float DeltaTime)override;

private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> AuraMoveContext;
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Shift;

	void Move(const FInputActionValue& InputActionValue);

	void ShiftPressed() { bShiftKeyDown = true; };
	void ShiftReleased() { bShiftKeyDown = false; };
	bool bShiftKeyDown = false;


	void CursorTrace();
	IEnemyInterface* LastActor;
	IEnemyInterface* ThisActor;
	FHitResult CursorHit;

	void AbilityInputPressed(FGameplayTag InputTag);
	void AbilityInputReleased(FGameplayTag InputTag);
	void AbilityInputHeld(FGameplayTag InputTag);


	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UAuraInputConfig> InputConfig;

	UPROPERTY()
	TObjectPtr<UAuraAbilitySystemComponent> AuraASC;

	UAuraAbilitySystemComponent* GetASC();


	FVector CachedDestination = FVector::ZeroVector;
	float FollowTime = 0.f;//鼠标Held下移动鼠标的时间
	float ShortPressThreshold = 0.15f;//短按阈值
	bool bAutoRuning = false;//为真时，每帧调用 AddMovementInput,
	bool bTargeting = false;//鼠标指针是否正指向敌人，用于区别攻击目标和移动目标

	UPROPERTY(EditDefaultsOnly)
	float AutoRunAcceptanceRadius = 50.f;//目的地的接收范围，到达这个范围认为到达了目的地，bAutoRuning设置为false

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;//线条组件，用于生成平滑移动路径

	void AutoRun();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageTextComponent> DamageTextComponentClass;
};
