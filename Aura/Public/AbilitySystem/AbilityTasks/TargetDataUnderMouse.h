// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "TargetDataUnderMouse.generated.h"

/**
	1. 定义一个multicast的delegate，它需要是BlueprintAssignable的，这里的delegate会作为Task的输出，当委托被触发后，会在蓝图中被执行。
	2. Task的输入是通过一个**static factory function**进行的，相当于**创建了一个当前Task的instance**。输入则在该函数中定义，这里官方说明尽量不要在本function中绑定delegate或callback。
	3. 最后一个部分是重写Activate()函数，在这里实际上执行任务的逻辑，而不要在static factory function中执行。
	4. 最后还有一个注意，就是要重写OnDestroy()函数，负责销毁任务。
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTargetDataUnderMouse, const FGameplayAbilityTargetDataHandle&, DataHandle);

UCLASS()
class AURA_API UTargetDataUnderMouse : public UAbilityTask
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Ability|Task", meta = (DisplayName="TargetDataUnderMouse",HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static UTargetDataUnderMouse* CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility);//工厂模式创建实例

	UPROPERTY(BlueprintAssignable)
	FTargetDataUnderMouse ValidData;

private:
	virtual void Activate() override;

	void SendMouseCursorData();

	void OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle,FGameplayTag ActivationTag);
};
