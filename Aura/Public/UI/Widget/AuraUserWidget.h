// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AuraUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//设置部件控制器
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;
protected:
	//部件控制器设置完成后执行，蓝图中实现用于设置子widget的控制器为Outer的控制器，即上面定义的WidgetController
	//这样子widget就可以使用父Widget控制器中存储的4个元素PS、AS等
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet();
};
