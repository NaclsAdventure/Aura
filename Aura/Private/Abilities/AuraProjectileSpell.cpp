

#include "Abilities/AuraProjectileSpell.h"
#include "Actor/AuraProjectile.h"
#include "Interaction/CombatInterface.h"
#include <AbilitySystemBlueprintLibrary.h>
#include "AbilitySystemComponent.h"
#include "Aura/Public/AuraGameplayTags.h"

void UAuraProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo,ActivationInfo,TriggerEventData);
}

void UAuraProjectileSpell::SpawnProjectille(const FVector& TargetLocation,const FVector& SpawnLocation,bool bOverridePitch,float PitchOverride)
{
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return; //在服务器端生成、处理此ProjectileSpell,客服端只复制其副本

	FRotator Rotation = (TargetLocation - SpawnLocation).Rotation();
	//Rotation.Pitch = 0.f;
	if (bOverridePitch)
	{
		Rotation.Pitch = PitchOverride;
	}
	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SpawnLocation);
	SpawnTransform.SetRotation(Rotation.Quaternion());


	/*
	* 异步加载和创建Actor,不会立即执行资源加载和实例化过程，而是将这些操作推迟到稍后的时间点执行,
	适用于需要在场景中动态生成大量对象或者在不希望阻塞主线程的情况下创建Actor的场景
	完成资源加载后，必须调用FinishSpawningActor 函数来最终完成Actor的实例化
	*/
	AAuraProjectile* Projectille = GetWorld()->SpawnActorDeferred<AAuraProjectile>(
		ProjectileClass,
		SpawnTransform,
		GetOwningActorFromActorInfo(),
		Cast<APawn>(GetOwningActorFromActorInfo()), //Instigator,发起者，对火焰弹来说就是Aura角色
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn
	);
		
	//给Projectile一个GE Spec来造成伤害
	UAbilitySystemComponent* SourceASC =  UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
	FGameplayEffectContextHandle GEContextHandle = SourceASC ->MakeEffectContext();
	//GEContextHandle.SetAbility(this);
	FGameplayEffectSpecHandle GESpectHandle = SourceASC ->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), GEContextHandle);
		
	//设置Set by Caller Magnitude
	FAuraGameplayTags GameplayTags = FAuraGameplayTags::Get();
		
	for (auto& Pair : DamageTypes)
	{
		const float ScaleDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(GESpectHandle, Pair.Key, ScaleDamage);
	}
	Projectille->DamageEffectSpecHandle = GESpectHandle;

	Projectille->FinishSpawning(SpawnTransform);//等资源加载完成后，必须通过调用 FinishSpawningActor 函数来最终完成Actor的实例化
	
}

