// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/AuraAIController.h"

#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

AAuraAIController::AAuraAIController()
{
	BehaviorTreeCompnent = CreateDefaultSubobject<UBehaviorTreeComponent>("BehabiorTreeComponent");
	check(BehaviorTreeCompnent);
	//AAIController里已经定义了,但没创建
	Blackboard = CreateDefaultSubobject<UBlackboardComponent>("BlackboardComponent");
	check(Blackboard);
}
