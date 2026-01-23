// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FirstPersonCharacter.h"
#include "GameFramework/PlayerController.h"
#include "FirstPersonPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class HELLOFPS_API AFirstPersonPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	// 导入角色增强输入上下文
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Player Input",meta=(AllowPrivateAccess="true"))
	class UInputMappingContext* MovementInputMappingContext;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Player Input",meta=(AllowPrivateAccess="true"))
	class UInputMappingContext* LookInputMappingContext;
	
	UPROPERTY(EditAnywhere, Category = "Character|Respawn")
	TSubclassOf<AFirstPersonCharacter> CharacterClass;
	
	// “玩家”标识
	UPROPERTY(EditAnywhere, Category = "Character|Player")
	FName PlayerPawnTag = FName("Player");
	
protected:
	// 初始化
	virtual void BeginPlay() override;
	
	// 设置输入绑定
	virtual void SetupInputComponent() override;
	
	// 初始化 Pawn
	virtual void OnPossess(APawn* InPawn) override;
	
	// 角色的 Pawn 被销毁时交由蓝图执行的命令
	UFUNCTION()
	void OnPawnDestroyed(AActor* DestroyedActor);
	
	// 受伤处理逻辑
	UFUNCTION()
	void OnPawnDamaged(float LifePercent);
};
