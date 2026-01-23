// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FirstPersonWeaponHolder.generated.h"

class AFirstPersonWeapon;
class UAnimMontage;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UFirstPersonWeaponHolder : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class HELLOFPS_API IFirstPersonWeaponHolder
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.

public:
	/// <summary> 武器基本信息设置 </summary>
	// 武器网格
	virtual void AttachWeaponMeshes(AFirstPersonWeapon* Weapon) = 0;
	
	// 播放开火动画
	virtual void PlayFiringAnim(UAnimMontage* Anim) = 0;
	
	// 武器后坐力
	virtual void AddWeaponRecoil(float Recoil) = 0;
	
	// 武器HUD更新：子弹数量
	virtual void UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize) = 0;
	
	/// <summary> 武器与游戏角色交互 </summary>
	// 瞄准位置计算
	virtual FVector GetWeaponTargetLocation() = 0;
	
	// 为角色添加武器
	virtual void AddWeaponClass(const TSubclassOf<AFirstPersonWeapon>& Weapon) = 0;
	
	// 武器激活处理事件
	virtual void OnWeaponActivated(AFirstPersonWeapon* Weapon) = 0;
	
	// 武器取消触发处理事件
	virtual void OnWeaponDeactivated(AFirstPersonWeapon* Weapon) = 0;
	
	// 副武器冷却完毕处理事件
	virtual void OnSemiWeaponRefire() = 0;
};
