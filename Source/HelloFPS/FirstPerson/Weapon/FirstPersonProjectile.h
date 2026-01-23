// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "FirstPersonProjectile.generated.h"

UCLASS(abstract)
class HELLOFPS_API AFirstPersonProjectile : public AActor
{
	GENERATED_BODY()
	
	// 碰撞箱
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollisionComponent;
	
	// 子弹运动处理元件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovement;

protected:
	// 子弹的冲击力
	UPROPERTY(EditAnywhere, Category = "Projectile|Hit", meta = (ClampMin = 0, ClampMax = 50000))
	float PhysicsForce = 100.f;
	
	// 子弹伤害
	UPROPERTY(EditAnywhere, Category = "Projectile|Hit", meta = (ClampMin = 0, ClampMax = 100))
	float HitDamage = 30.0f;
	
	// 伤害类型
	UPROPERTY(EditAnywhere, Category = "Projectile|Hit")
	TSubclassOf<UDamageType> HitDamageType;
	
	// 可攻击角色标记
	UPROPERTY(EditAnywhere, Category = "Projectile|Hit")
	bool bDamageOwner = false;
	
	// 是否爆炸（榴弹）
	UPROPERTY(EditAnywhere, Category = "Projectile|Explosion")
	bool bExplodeOnHit = false;
	
	// 爆炸范围
	UPROPERTY(EditAnywhere, Category = "Projectile|Explosion", meta = (ClampMin = 0, ClampMax = 5000, Units = "cm"))
	float ExplosionRadius = 500.0f;
	
	// 是否击中标记
	bool bHit = false;
	
	// 子弹延迟销毁时长
	UPROPERTY(EditAnywhere, Category = "Projectile|Destruction", meta = (ClampMin = 0, ClampMax = 5, Units = "s"))
	float DeferredDestructionTime = 1.0f;
	
	// 子弹延迟销毁计时器
	FTimerHandle DestructionTimer;
	
public:	
	// Sets default values for this actor's properties
	AFirstPersonProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	// 处理子弹击中的逻辑
	virtual void NotifyHit(
		UPrimitiveComponent* MyComp, 
		AActor* Other, 
		UPrimitiveComponent* OtherComp, 
		bool bSelfMoved, 
		FVector HitLocation, 
		FVector HitNormal, 
		FVector NormalImpulse, 
		const FHitResult& Hit
	) override;

protected:
	// 爆炸范围处理
	void ExplosionCheck(const FVector& ExplosionCenter);
	
	// 击中指定角色的处理逻辑
	void ProcessHit(AActor* HitActor, UPrimitiveComponent* HitComp, const FVector& HitLocation, const FVector& HitDirection);
	
	// 交由蓝图控制的子弹命中的处理逻辑
	UFUNCTION(BlueprintImplementableEvent, Category = "Projectile", meta = (DisplayName = "On Projectile Hit"))
	void BP_OnProjectileHit(const FHitResult& Hit);
	
	// 子弹延时销毁的处理逻辑
	void OnDeferredDestruction();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
