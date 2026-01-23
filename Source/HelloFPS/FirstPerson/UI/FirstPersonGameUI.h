// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FirstPersonGameUI.generated.h"

/**
 * 
 */
UCLASS()
class HELLOFPS_API UFirstPersonGameUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintImplementableEvent, Category = "FPS Game", meta = (DisplayName = "Update Score"))
	void BP_UpdateScore(uint8 PlayerID, int32 Score);
};
