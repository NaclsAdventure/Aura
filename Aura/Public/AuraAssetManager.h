// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "AuraAssetManager.generated.h"

/**
 * Asset Manager也是一个全局的单例
 */
UCLASS()
class AURA_API UAuraAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:
	static const UAuraAssetManager& Get();
protected:
	//在此出初始化其它自定义单例管理器
	virtual void StartInitialLoading()override;
private:
	
};
