// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FirstPersonProjectile.h"
#include "FirstPersonWeaponHolder.h"
#include "GameFramework/Actor.h"
#include "FirstPersonWeapon.generated.h"

UCLASS(abstract)
class HELLOFPS_API AFirstPersonWeapon : public AActor
{
	GENERATED_BODY()

	// 第一人称透视网格
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;
	
	// 第三人称透视网格（观察其他角色）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* ThirdPersonMesh;

protected:

	// 指向武器持有者的指针
	IFirstPersonWeaponHolder* WeaponOwner;
	
	// 子弹样式
	UPROPERTY(EditAnywhere, Category = "Ammo")
	TSubclassOf<AFirstPersonProjectile> ProjectileClass;
	
	// 弹匣容量
	UPROPERTY(EditAnywhere, Category = "Ammo", meta = (ClampMin = 0, ClampMax = 100))
	int32 MagazineSize = 6;
	
	// 当前弹匣中的子弹数量
	int32 CurrentBullets = 0;

	// 当前武器的开火动作
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* FiringAnimMontage;
	
	// 武器第一人称材质动画实例
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	TSubclassOf<UAnimInstance> FirstPersonAnimInstanceClass;
	
	// 武器第三人称材质动画实例
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	TSubclassOf<UAnimInstance> ThirdPersonAnimInstanceClass;

	// 瞄准光锥的顶角
	UPROPERTY(EditAnywhere, Category = "Aim", meta = (ClampMin = 0, ClampMax = 90, Units = "Degrees"))
	float AimVariance = 0.0f;
	
	// 开火时附带的后坐力
	UPROPERTY(EditAnywhere, Category = "Aim", meta = (ClampMin = 0, ClampMax = 100))
	float FiringRecoil = 0.0f;
	
	// 枪口子弹发射插槽
	UPROPERTY(EditAnywhere, Category = "Aim")
	FName MuzzleSocketName;
	
	// 枪口位置偏移
	UPROPERTY(EditAnywhere, Category = "Aim", meta = (ClampMin = 0, ClampMax = 1000, Units = "cm"))
	float MuzzleOffset = 10.0f;
	
	// 武器是否为全自动发射
	UPROPERTY(EditAnywhere, Category = "Refire")
	bool bFullAuto = false;
	
	// 全自动、半自动武器的“攻速”
	UPROPERTY(EditAnywhere, Category = "Refire", meta = (ClampMin = 0, ClampMax = 5, Units = "s"))
	float RefireRate = 0.5f;
	
	// 距上次开火的时间
	float TimeOfLastShot = 0.0f;
	
	// 当前武器是否正在开火?
	bool bIsFiring = false;
	
	// 全自动武器的连发计时器
	FTimerHandle RefireTimer;

	
public:	
	// Sets default values for this actor's properties
	AFirstPersonWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Gameplay Cleanup
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 武器的持有者被清除时调用
	UFUNCTION()
	void OnOwnerDestroyed(AActor* DestroyedActor);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
public:
	// 切换到当前武器（设为激活状态）
	void ActivateWeapon();
	
	// 切换到下一把武器（设为未激活状态）
	void DeactivateWeapon();
	
	// 开始开火
	void StartFiring();
	
	// 停止开火
	void StopFiring();
	
protected:
	// 当前武器开火函数
	virtual void Fire();
	
	// 武器冷却结束调用该函数
	void FireCooldownExpired();
	
	// 向指定方向发射一颗子弹
	virtual void FireProjectile(const FVector& TargetLocation);
	
	// 计算当前武器发射子弹的相关参数
	FTransform CalculateProjectileSpawnTransform(const FVector& TargetLocation) const;

public:
	/// <summary> 暴露给引擎的函数 </summary>
	// 蓝图调用：获取第一人称网格
	UFUNCTION(BlueprintPure, Category = "Weapon")
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; };

	// 蓝图调用：获取第三人称网格
	UFUNCTION(BlueprintPure, Category = "Weapon")
	USkeletalMeshComponent* GetThirdPersonMesh() const { return ThirdPersonMesh; };

	// 获取第一人称动画实例
	const TSubclassOf<UAnimInstance>& GetFirstPersonAnimInstanceClass() const;
	
	// 获取第三人称动画实例
	const TSubclassOf<UAnimInstance>& GetThirdPersonAnimInstanceClass() const;
	
	// 获取弹匣容量
	int32 GetMagazineSize() const { return MagazineSize; };
	
	// 获取当前剩余子弹数
	int32 GetBulletCount() const { return CurrentBullets; };	
};
