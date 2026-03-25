// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/AuraPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Interaction/EnemyInterface.h"
#include "Input/AuraInputComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Components/SplineComponent.h"
#include "AuraGameplayTags.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "GameFramework/Character.h"
#include "UI/Widget/DamageTextComponent.h"

AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;	//开启网络同步

	Spline = CreateDefaultSubobject<USplineComponent>("Spline");
}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(AuraMoveContext);	//断言检查Context是否存在，不存在就奔溃

	//得到本地玩家的增强输入子系统
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(AuraMoveContext, 0);//添加映射上下文
	}

	bShowMouseCursor = true;//显示鼠标
	DefaultMouseCursor = EMouseCursor::Default;//鼠标样式

	//控制器输入模式
	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);//不锁定鼠标，比如FPS游戏准星就锁定在屏幕中间
	InputModeData.SetHideCursorDuringCapture(false);//拖动时不隐藏鼠标

	SetInputMode(InputModeData);
}

void AAuraPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UAuraInputComponent* AuraInputComponent = CastChecked<UAuraInputComponent>(InputComponent);
	AuraInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AAuraPlayerController::Move);
	AuraInputComponent->BindAction(IA_Shift, ETriggerEvent::Started, this, &ThisClass::ShiftPressed);
	AuraInputComponent->BindAction(IA_Shift, ETriggerEvent::Completed, this, &ThisClass::ShiftReleased);
	AuraInputComponent->BindAbilityActions(InputConfig, this, &ThisClass::AbilityInputPressed, &ThisClass::AbilityInputReleased, &ThisClass::AbilityInputHeld);
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	CursorTrace();
	AutoRun();
}

void AAuraPlayerController::ShowDamageNumber_Implementation(float DamageAmount, ACharacter* TargetCharacter,bool bBlockedHit,bool bCriticalHit)
{
	if (TargetCharacter && DamageTextComponentClass&&IsLocalController())
	{
		//参数:(UObject* Outer, const UClass* Class,...)第一个是WidgetCompoent的Outer,所以不能填this,需要填写正确的父子关系
		//		UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(this, DamageTextComponentClass);
		UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent();//动态创建组件，需要手动注册
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);//创建完成先附加到目标角色上作为起始位置，然后脱离并播放动画
		DamageText->SetDamageText(DamageAmount,bBlockedHit,bCriticalHit);
	}
}

void AAuraPlayerController::Move(const FInputActionValue& InputActionValue)
{
	/*
	* 三步：获取角色朝向方向、转换输入值、转发移动组件
	* TIPS:ForwardDirection:是相机指向角色的方向，不是我们要的角色移动的前向,我们要用的是控制器的前向
	*/

	//利用控制器的旋转构造旋转矩阵：通常表示一个坐标系（控制器所在世界坐标系）相对于另一个坐标系（角色自身的坐标系）的旋转变换
	const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	FRotationMatrix ControllerYawMatrix=FRotationMatrix(YawRotation);
	//在3x3的旋转矩阵中，每一列向量表示了物体本地坐标系中的一个轴在世界坐标系中的方向。
	//UE是左手系，X是前向
	const FVector ForwardDirection = ControllerYawMatrix.GetUnitAxis(EAxis::X);
	const FVector RightDirection = ControllerYawMatrix.GetUnitAxis(EAxis::Y);
	
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();

	//此处不用Check 是因为PlayerController在UE的生命周期中是很靠前的，执行到此处，Pawn还未生成，会导致崩溃
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		//输入组件是右手系，前向是Y
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
}

void AAuraPlayerController::CursorTrace()
{
	GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, CursorHit);
	if (!CursorHit.bBlockingHit)	return;

	LastActor = ThisActor;
	ThisActor = Cast<IEnemyInterface>(CursorHit.GetActor());

	/*	鼠标指针的追踪结果：
	*	LastActor=nullptr,ThisActor=nullptr;
	*		-什么都不做
	*	LastActor=nullptr,ThisActor!=nullptr;
	*		-ThisActor->Highlight()
	* 	LastActor!=nullptr,ThisActor=nullptr;
	*		-LastActor->UnHighlight()
	* 	LastActor!=nullptr,ThisActor!=nullptr;
	*		-LastActor=ThisActor
	*			-什么都不在做
	*		-LastActor!=ThisActor
	*			-LastActor->UnHighlight();ThisActor->Highlight()
	*/

	if (LastActor != ThisActor)
	{
		if (LastActor) LastActor->UnHighlight();
		if (ThisActor) ThisActor->Highlight();
	}
}

void AAuraPlayerController::AbilityInputPressed(FGameplayTag InputTag)
{
	if (InputTag.MatchesTagExact(FAuraGameplayTags::Get().InputTag_LMB))
	{
		bTargeting = ThisActor ? true : false;
		bAutoRuning = false;
	}
}

void AAuraPlayerController::AbilityInputReleased(FGameplayTag InputTag)
{
	if (!InputTag.MatchesTagExact(FAuraGameplayTags::Get().InputTag_LMB))
	{
		if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);
		return;
	}

	if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);

	if (!bTargeting && !bShiftKeyDown)
	{
		const APawn* ControlledPawn = GetPawn();
		if (FollowTime <= ShortPressThreshold && ControlledPawn)
		{
			if (UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawn->GetActorLocation(), CachedDestination))
			{
				Spline->ClearSplinePoints();
				for (const FVector& PointLoc : NavPath->PathPoints)
				{
					Spline->AddSplinePoint(PointLoc, ESplineCoordinateSpace::World);
					DrawDebugSphere(GetWorld(), PointLoc, 8.f, 8, FColor::Green, false, 5.f);
				}

				if (NavPath->PathPoints.Num()>0)
				{
					CachedDestination = NavPath->PathPoints[NavPath->PathPoints.Num() - 1];
					bAutoRuning = true;
				}
			}
		}
		FollowTime = 0.f;
		bTargeting = false;
	}
}

void AAuraPlayerController::AbilityInputHeld(FGameplayTag InputTag)
{
	//如果不是LMB，这此操作识别为其它按键，激活技能，转发ASC中处理
	if (!InputTag.MatchesTagExact(FAuraGameplayTags::Get().InputTag_LMB))
	{
		if (GetASC()) GetASC()->AbilityInputTagHeld(InputTag);
		return;
	}
	//如果鼠标指针指向敌人，或者按住shift,识别为LMB的激活技能，转发ASC处理
	if (bTargeting||bShiftKeyDown)
	{
		if (GetASC()) GetASC()->AbilityInputTagHeld(InputTag);
		return;
	}
	else//移动
	{
		FollowTime += GetWorld()->GetDeltaSeconds();
		if (CursorHit.bBlockingHit) CachedDestination = CursorHit.ImpactPoint;

		if (APawn* ControlledPawn = GetPawn())
		{
			const FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection);
		}
	}
}

UAuraAbilitySystemComponent* AAuraPlayerController::GetASC()
{
	if (AuraASC == nullptr) AuraASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn()));
	return AuraASC;
}

void AAuraPlayerController::AutoRun()
{
	if (!bAutoRuning) return;
	if (APawn* ControlledPawn = GetPawn())
	{
		//角色的实际位置不一定完全在曲线Spline上，可能有偏移，取曲线上最接近当前角色位置的点的切线方向作为角色前进方向
		const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
		const FVector Direction = Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
		ControlledPawn->AddMovementInput(Direction);

		const float DistanceTonDestination = (LocationOnSpline - CachedDestination).Length();
		if (DistanceTonDestination <= AutoRunAcceptanceRadius)
		{
			bAutoRuning = false;
		}
	}
}
