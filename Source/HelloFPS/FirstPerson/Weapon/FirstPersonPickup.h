// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FirstPersonPickup.generated.h"

class USphereComponent;
class UPrimitiveComponent;
class AFirstPersonWeapon;

// 武器信息项
USTRUCT(BlueprintType)
struct FWpTableRow : public FTableRowBase
{
	GENERATED_BODY()
	
	// 网格显示
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UStaticMesh> StaticMesh;
	
	// 武器类型
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFirstPersonWeapon> WeaponToSpawn;
};

UCLASS(abstract)
class HELLOFPS_API AFirstPersonPickup : public AActor
{
	GENERATED_BODY()
	
	// 球形拾取范围
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* SphereCollision;
	
	// 武器拾取网格
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;
	
protected:
	// 拾取物的数据信息
	UPROPERTY(EditAnywhere, Category = "Pickup")
	FDataTableRowHandle WeaponType;
	
	// 拾取物的武器类型
	TSubclassOf<AFirstPersonWeapon> WeaponClass;
	
	// 重新生成拾取物的时间间隔
	UPROPERTY(EditAnywhere, Category = "Pickup", meta = (ClampMin = 0, ClampMax = 120, Units = "s"))
	float RespawnTime = 10.0f;
	
	FTimerHandle RespawnTimer;
	
public:	
	// Sets default values for this actor's properties
	AFirstPersonPickup();

protected:
	// 构造时调用的脚本
	virtual void OnConstruction(const FTransform& Transform) override;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	// 碰撞箱重叠逻辑处理
	UFUNCTION()
	virtual void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

protected:
	// 重新生成拾取物
	void RespawnPickup();
	
	// 交由蓝图处理的拾取物生成逻辑
	UFUNCTION(BlueprintImplementableEvent, Category = "Pickup", meta = (DisplayName = "OnRespawn"))
	void BP_OnRespawn();
	
	// 拾取物生成完毕后设为有效
	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void FinishRespawn();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
