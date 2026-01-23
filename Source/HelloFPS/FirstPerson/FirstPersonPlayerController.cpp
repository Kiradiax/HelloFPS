// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPerson/FirstPersonPlayerController.h"
#include "FirstPerson/FirstPersonCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void AFirstPersonPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AFirstPersonPlayerController::SetupInputComponent()
{
	if (IsLocalPlayerController())
	{
		// 添加增强输入上下文
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MovementInputMappingContext, 0);
			Subsystem->AddMappingContext(LookInputMappingContext, 0);
		}
	}
}

void AFirstPersonPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	// 绑定 pawn 的销毁委托
	InPawn->OnDestroyed.AddDynamic(this, &AFirstPersonPlayerController::OnPawnDestroyed);
	
	// 识别玩家
	if (AFirstPersonCharacter* FirstPersonCharacter = Cast<AFirstPersonCharacter>(InPawn))
	{
		// 将所在的 pawn 标记为玩家
		FirstPersonCharacter->Tags.Add(PlayerPawnTag);
		
		// 绑定 pawn 的委托
		//
	}
}

void AFirstPersonPlayerController::OnPawnDestroyed(AActor* DestroyedActor)
{
	// 获取角色出生点
	TArray<AActor*> ActorList;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), ActorList);
	
	if (ActorList.Num() > 0)
	{
		// 随机选择一个出生点将玩家复活
		AActor* RandomPlayerStart = ActorList[FMath::RandRange(0, ActorList.Num() - 1)];
		const FTransform SpawnTransform = RandomPlayerStart->GetActorTransform();
		
		if (AFirstPersonCharacter* RespawnedCharacter = GetWorld()->SpawnActor<AFirstPersonCharacter>(CharacterClass, SpawnTransform))
		{
			Possess(RespawnedCharacter);
		}
	}
}

void AFirstPersonPlayerController::OnPawnDamaged(float LifePercent)
{
	// ;
}
