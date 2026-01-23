// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FirstPersonGameMode.generated.h"

/**
 * 
 */
UCLASS(abstract)
class HELLOFPS_API AFirstPersonGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:
	// UI 逻辑
	
protected:
	// 游戏初始化
	virtual void BeginPlay() override;
	
public:
	// 计分逻辑
};
