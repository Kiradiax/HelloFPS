// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HelloFPSCharacter.h"
#include "Weapon/FirstPersonWeaponHolder.h"
#include "FirstPersonCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDamageHandlerDelegate, float, LifePercent);

/**
 * 
 */
UCLASS(abstract) 
class HELLOFPS_API AFirstPersonCharacter : public AHelloFPSCharacter, public IFirstPersonWeaponHolder
{
	GENERATED_BODY()
	
public:
	AFirstPersonCharacter();
	
protected:
	// 开火输入动作
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* FireAction;
	
	// 切换武器的输入动作
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SwitchWeaponAction;
	
	// 第一人称网格的武器插槽
	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName FirstPersonWeaponSocket = FName("HandGrip_R");
	
	// 第三人称网格的武器插槽
	UPROPERTY(EditAnywhere, Category = "Weapons")
	FName ThirdPersonWeaponSocket = FName("HandGrip_R");
	
	// 最远瞄准距离
	UPROPERTY(EditAnywhere, Category = "Aim", meta = (ClampMin = 0, ClampMax = 100000, Units = "cm"))
	float MaxAimDistance = 10000.0f;
	
	// 最大血量和当前血量
	UPROPERTY(EditAnywhere, Category = "Health")
	float MaxHP = 500.0f;
	float CurrentHP = 0.0f;
	
	// 当前角色的武器列表
	TArray<AFirstPersonWeapon*> OwnedWeapons;
	
	// 当前角色持有的武器
	TObjectPtr<AFirstPersonWeapon> CurrentWeapon;
	
	UPROPERTY(EditAnywhere, Category = "Destruction", meta = (Units = "s"))
	float RespawnTime = 5.0f;
	
	FTimerHandle RespawnTimer;

public:
	// 受到伤害时的委托事件
	FDamageHandlerDelegate OnDamaged;
	
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	virtual void BeginPlay() override;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	virtual void Tick(float DeltaTime) override;
	
public:
	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStartFiring();
	
	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoStopFiring();
	
	UFUNCTION(BlueprintCallable, Category = "Input")
	void DoSwitchWeapon();
	
public:
	// --- IFirstPersonWeaponHolder 的接口实现 ---
	
	// 添加武器网格
	virtual void AttachWeaponMeshes(AFirstPersonWeapon* Weapon) override;
	
	// 播放开火动画
	virtual void PlayFiringAnim(UAnimMontage* Anim) override;
	
	// 添加后坐力
	virtual void AddWeaponRecoil(float Recoil) override;
	
	// 武器当前状态 HUD 更新
	virtual void UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize) override;
	
	// 获取武器目标位置
	virtual FVector GetWeaponTargetLocation() override;
	
	// 将当前武器添加到玩家
	virtual void AddWeaponClass(const TSubclassOf<AFirstPersonWeapon>& Weapon) override;
	
	// 切换到当前武器
	virtual void OnWeaponActivated(AFirstPersonWeapon* Weapon) override;
	
	// 切换到下一把武器
	virtual void OnWeaponDeactivated(AFirstPersonWeapon* Weapon) override;
	
	// 半自动武器开火（检测开火的冷却时间）
	virtual void OnSemiWeaponRefire() override;
	
	// --- 以上为 IFirstPersonWeapon 的接口实现 ---
	
public:
	// 受伤处理逻辑
	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	
protected:
	
	AFirstPersonWeapon* FindWeaponOfType(TSubclassOf<AFirstPersonWeapon> WeaponClass) const;
	
	// 当角色血量耗尽时，角色死亡
	void Die();
	
	// 交由蓝图处理角色的死亡逻辑
	UFUNCTION(BlueprintImplementableEvent, Category = "Character", meta = (DisplayName = "On Death"))
	void BP_OnDeath();
	
	// 角色复活（由复活定时器通过销毁当前角色实现）
	void OnRespawn();
};
