// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AuraUserWidgetController.h"
#include "AttributeMenuWidgetController.generated.h"

class UAttributeInfo;
struct FAuraAttributeInfo;
struct FGameplayTag;
struct FGameplayAttribute;

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAttributeInfoSignature, const FAuraAttributeInfo&,Info);



UCLASS(BlueprintType,Blueprintable)
class AURA_API UAttributeMenuWidgetController : public UAuraUserWidgetController
{
	GENERATED_BODY()
public:
	/** AuraUserWidgetController*/
	//广播初值
	virtual void BroadcastInitialValues()override;

	//绑定属性监听委托
	virtual void BindCallbacksToDependencies()override;
	/** AuraUserWidgetController*/
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UAttributeInfo> AttributeInfo;//Data Asset表，蓝图中关联

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FAttributeInfoSignature AttributeInfoDelegate;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attribute Points")
	FOnPlayerStatChangedSignature OnPlayerAttributePointsChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attribute Points")
	FOnPlayerStatChangedSignature OnPlayerSpellPointsChangedDelegate;

private:
	void BroadcastAttributeInfo(const FGameplayTag& AttributeTag,const FGameplayAttribute& Attribute);
};
