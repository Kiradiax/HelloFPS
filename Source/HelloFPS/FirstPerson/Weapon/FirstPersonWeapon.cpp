// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPerson/Weapon/FirstPersonWeapon.h"
#include "FirstPersonWeaponHolder.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
AFirstPersonWeapon::AFirstPersonWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	// 创建第一人称 mesh
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));
	FirstPersonMesh->SetupAttachment(RootComponent);
	
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	FirstPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	FirstPersonMesh->bOnlyOwnerSee = true;
	
	// 创建第三人称 mesh
	ThirdPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Third Person Mesh"));
	ThirdPersonMesh->SetupAttachment(RootComponent);
	
	ThirdPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	ThirdPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::WorldSpaceRepresentation);
	ThirdPersonMesh->bOwnerNoSee = true;
}

// Called when the game starts or when spawned
void AFirstPersonWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	// 绑定持有者的销毁委托事件
	GetOwner()->OnDestroyed.AddDynamic(this, &AFirstPersonWeapon::OnOwnerDestroyed);
	
	WeaponOwner = Cast<IFirstPersonWeaponHolder>(GetOwner());
	
	// 弹匣填充
	CurrentBullets = MagazineSize;
	
	// 网格吸附
	WeaponOwner->AttachWeaponMeshes(this);
}

void AFirstPersonWeapon::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	// 清除连发计时器
	GetWorld()->GetTimerManager().ClearTimer(RefireTimer);
}

void AFirstPersonWeapon::OnOwnerDestroyed(AActor* DestroyedActor)
{
	// 确保武器持有者被销毁时当前武器被销毁
	Destroy();
}

void AFirstPersonWeapon::ActivateWeapon()
{
	// 显示当前武器，并向持有者传递消息
	SetActorHiddenInGame(false);
	WeaponOwner->OnWeaponActivated(this);
}

void AFirstPersonWeapon::DeactivateWeapon()
{
	// 切换武器前必须先确保当前武器不在开火
	StopFiring();
	
	// 隐藏当前武器，并向持有者传递消息
	SetActorHiddenInGame(true);
	WeaponOwner->OnWeaponDeactivated(this);
}

void AFirstPersonWeapon::StartFiring()
{
	bIsFiring = true;
	
	// 检查距上次射击动作的时间差，便于后续玩家触发射击请求的处理
	const float TimeSinceLastShot = GetWorld()->GetTimeSeconds() - TimeOfLastShot;
	
	// 开火冷却时间计算
	if (TimeSinceLastShot > RefireRate)
	{
		Fire();
	} 
	else
	{
		// 全自动枪械可以直接启动
		if (bFullAuto)
		{
			GetWorld()->GetTimerManager().SetTimer(
				RefireTimer,
				this,
				&AFirstPersonWeapon::Fire,
				TimeSinceLastShot,
				false
			);
		}
	}
}

void AFirstPersonWeapon::StopFiring()
{
	bIsFiring = false;
	GetWorld()->GetTimerManager().ClearTimer(RefireTimer);
}

void AFirstPersonWeapon::Fire()
{
	// 防止玩家误触发开火
	if (!bIsFiring)
	{
		return;
	}
	
	// 发射子弹
	FireProjectile(WeaponOwner->GetWeaponTargetLocation());
	
	// 更新上次开火的时间
	TimeOfLastShot = GetWorld()->GetTimeSeconds();
	
	if (bFullAuto)
	{
		// 全自动武器不需要考虑冷却时间
		GetWorld()->GetTimerManager().SetTimer(
			RefireTimer,
			this,
			&AFirstPersonWeapon::Fire,
			RefireRate,
			false
		);
	} 
	else
	{
		// 半自动武器需要考虑冷却时间
		GetWorld()->GetTimerManager().SetTimer(
			RefireTimer,
			this,
			&AFirstPersonWeapon::FireCooldownExpired,
			RefireRate,
			false
		);
	}
}

void AFirstPersonWeapon::FireCooldownExpired()
{
	// 向武器持有者传递消息
	WeaponOwner->OnSemiWeaponRefire();
}

void AFirstPersonWeapon::FireProjectile(const FVector& TargetLocation)
{
	// 获得子弹的 transform
	FTransform ProjectileTransform = CalculateProjectileSpawnTransform(TargetLocation);
	
	// 产生子弹
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;
	SpawnParams.Owner = GetOwner();
	
	AFirstPersonProjectile* Projectile = GetWorld()->SpawnActor<AFirstPersonProjectile>(ProjectileClass, ProjectileTransform, SpawnParams);

	// 播放开火动画
	WeaponOwner->PlayFiringAnim(FiringAnimMontage);
	
	// 添加后坐力
	WeaponOwner->AddWeaponRecoil(FiringRecoil);
	
	// 消耗子弹
	--CurrentBullets;
	
	// 子弹打完后，进入装弹流程
	// 目前暂时用瞬间装填代替，后续将实现手动换弹功能
	if (CurrentBullets <= 0)
	{
		CurrentBullets = MagazineSize;
	}
	
	// 更新 HUD 显示
	WeaponOwner->UpdateWeaponHUD(CurrentBullets, MagazineSize);
}

FTransform AFirstPersonWeapon::CalculateProjectileSpawnTransform(const FVector& TargetLocation) const
{
	const FVector MuzzleLoc = FirstPersonMesh->GetSocketLocation(MuzzleSocketName);
	
	const FVector SpawnLoc = MuzzleLoc + (TargetLocation - MuzzleLoc).GetSafeNormal() * MuzzleOffset;
	
	const FRotator AimRot = UKismetMathLibrary::FindLookAtRotation(SpawnLoc, TargetLocation + (UKismetMathLibrary::RandomUnitVector() * AimVariance));
	
	return FTransform(AimRot, SpawnLoc, FVector::OneVector);
}

const TSubclassOf<UAnimInstance>& AFirstPersonWeapon::GetFirstPersonAnimInstanceClass() const
{
	return FirstPersonAnimInstanceClass;
}

const TSubclassOf<UAnimInstance>& AFirstPersonWeapon::GetThirdPersonAnimInstanceClass() const
{
	return ThirdPersonAnimInstanceClass;
}

// Called every frame
void AFirstPersonWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

