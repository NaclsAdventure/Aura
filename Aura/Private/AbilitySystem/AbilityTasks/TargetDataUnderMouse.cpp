// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilityTasks/TargetDataUnderMouse.h"
#include "AbilitySystemComponent.h"

UTargetDataUnderMouse* UTargetDataUnderMouse::CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility)
{
    UTargetDataUnderMouse* MyObj = NewAbilityTask<UTargetDataUnderMouse>(OwningAbility);

    return MyObj;
}

void UTargetDataUnderMouse::Activate()
{
    Super::Activate();

    const bool bIsLocallyControlled = Ability->GetCurrentActorInfo()->IsLocallyControlled();
    if (bIsLocallyControlled)
    {
        SendMouseCursorData();
    }
    else
    {
        //服务器端：监听TargetData
        const FGameplayAbilitySpecHandle SpecHandle = GetAbilitySpecHandle();
        const FPredictionKey ActivationPredicionKey = GetActivationPredictionKey();
        //如果TargetData在TargetSetDelegate委托绑定后到达，正常
        AbilitySystemComponent.Get()->AbilityTargetDataSetDelegate(SpecHandle, ActivationPredicionKey).AddUObject(this, &UTargetDataUnderMouse::OnTargetDataReplicatedCallback);
        //如果TargetData在委托绑定前到达，需要重新调用一次TargetSetDelegate委托把到达后的数据广播给服务器
        const bool bCallDelegate = AbilitySystemComponent.Get()->CallReplicatedTargetDataDelegatesIfSet(SpecHandle, ActivationPredicionKey);
        if (!bCallDelegate)//如果TargetData没到，等待
        {
            SetWaitingOnRemotePlayerData();
        }
    }
}

void UTargetDataUnderMouse::SendMouseCursorData()
{
    /**预测窗口 To be called on server when a new prediction key is received from the client (In an RPC). */
    FScopedPredictionWindow ScopedPrediction(AbilitySystemComponent.Get());

    FGameplayAbilityTargetData_SingleTargetHit* Data = new  FGameplayAbilityTargetData_SingleTargetHit();

    APlayerController* PC = Ability->GetCurrentActorInfo()->PlayerController.Get();
    FHitResult CursorHit;
    PC->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, CursorHit);

    FGameplayAbilityTargetDataHandle DataHandle;
    Data->HitResult = CursorHit;
    DataHandle.Add(Data);

    AbilitySystemComponent->ServerSetReplicatedTargetData(
        GetAbilitySpecHandle(), 
        GetActivationPredictionKey(), 
        DataHandle,
        FGameplayTag(), 
        /*
         *一个预测密钥本身就是一个由客户端中心生成的唯一ID。客户端会把这个密钥发送给服务器，并且用这个密钥关联预测行为和副作用。
         * FPredictionKey 总是从客户端发向服务器，但是当服务器复制到客户端时，他们“仅仅”复制到 发送密钥到服务器的 客户端。
        */
        AbilitySystemComponent->ScopedPredictionKey//当前的预测密钥，在FScopedPredictionWindow中生成

    );

    if (ShouldBroadcastAbilityTaskDelegates())//保证Ability是激活的
    {
        ValidData.Broadcast(DataHandle);
    }
}

void UTargetDataUnderMouse::OnTargetDataReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag)
{
    //告知TargetData以到达，清除Spec和key的缓存
    AbilitySystemComponent.Get()->ConsumeClientReplicatedTargetData(GetAbilitySpecHandle(), GetActivationPredictionKey());

    if (ShouldBroadcastAbilityTaskDelegates())
    {
        ValidData.Broadcast(DataHandle);
    }
}
