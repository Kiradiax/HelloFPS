// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPerson/FirstPersonCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Weapon/FirstPersonWeapon.h"
#include "Camera/CameraComponent.h"

AFirstPersonCharacter::AFirstPersonCharacter()
{
	// PrimaryActorTick.bCanEverTick = true;
	
	// 配置移动参数
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 600.0f, 0.0f);
}

void AFirstPersonCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	// 恢复到满血
	CurrentHP = MaxHP;
	
	// 广播消息，用于蓝图更新
	OnDamaged.Broadcast(1.0f);
}

void AFirstPersonCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	// 重设复活计时器
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimer);
}


void AFirstPersonCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);	
}

void AFirstPersonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// 简单的移动、观看、跳跃等输入交由父类处理
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// 绑定增强输入
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// 开火动作
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AFirstPersonCharacter::DoStartFiring);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AFirstPersonCharacter::DoStopFiring);
		
		// 切换武器动作
		EnhancedInputComponent->BindAction(SwitchWeaponAction, ETriggerEvent::Triggered, this, &AFirstPersonCharacter::DoSwitchWeapon);
	}
}

float AFirstPersonCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	// 如果角色已死亡，则忽略受伤处理
	if (CurrentHP <= 0.0f)
	{
		return 0.0f;
	}
	
	// 扣血
	CurrentHP -= Damage;
	
	// 检查是否已死亡
	if (CurrentHP <= 0.0f)
	{
		Die();
	}
	
	// 更新血量显示
	OnDamaged.Broadcast(FMath::Max(0.0f, CurrentHP / MaxHP));
	
	return Damage;
}

void AFirstPersonCharacter::DoStartFiring()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFiring();
	}
}

void AFirstPersonCharacter::DoStopFiring()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFiring();
	}
}

void AFirstPersonCharacter::DoSwitchWeapon()
{
	// 两把武器以上才能切换
	if (OwnedWeapons.Num() > 1)
	{
		// 取消激活当前武器
		CurrentWeapon->DeactivateWeapon();
		
		// 寻找当前武器在持有武器栏中的索引位置，以便后续计算下一把武器的索引
		int32 WeaponIndex = OwnedWeapons.Find(CurrentWeapon);
		
		// 实现武器列表的循环索引
		if (WeaponIndex == OwnedWeapons.Num() - 1)
		{
			WeaponIndex = 0;
		}
		else
		{
			++WeaponIndex;
		}
		
		// 切换到新武器，并激活使用它
		CurrentWeapon = OwnedWeapons[WeaponIndex];
		CurrentWeapon->ActivateWeapon();
	}
}

void AFirstPersonCharacter::AttachWeaponMeshes(AFirstPersonWeapon* Weapon)
{
	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);
	
	// 为 actor 添加网格
	Weapon->AttachToActor(this, AttachmentRule);
	
	// 将武器网格添加到角色的手持插槽中
	Weapon->GetFirstPersonMesh()->AttachToComponent(GetFirstPersonMesh(), AttachmentRule, FirstPersonWeaponSocket);
	Weapon->GetThirdPersonMesh()->AttachToComponent(GetMesh(), AttachmentRule, FirstPersonWeaponSocket);
}

void AFirstPersonCharacter::PlayFiringAnim(UAnimMontage* Anim)
{
	
}

void AFirstPersonCharacter::AddWeaponRecoil(float Recoil)
{
	// 以向上偏移的形式实现后坐力
	AddControllerPitchInput(Recoil);
}

void AFirstPersonCharacter::UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize)
{
	;
}

FVector AFirstPersonCharacter::GetWeaponTargetLocation()
{
	FHitResult OutHit;
	
	// 定义瞄准射线
	const FVector Start = GetFirstPersonCameraComponent()->GetComponentLocation();
	const FVector End = Start + (GetFirstPersonCameraComponent()->GetForwardVector() * MaxAimDistance);
	
	// 碰撞检测忽略自身（计算碰撞目标）
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	
	GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, QueryParams);
	
	// 返回值：击中的目标或射线末端
	return OutHit.bBlockingHit ? OutHit.ImpactPoint : OutHit.TraceEnd;
}

void AFirstPersonCharacter::AddWeaponClass(const TSubclassOf<AFirstPersonWeapon>& Weapon)
{
	AFirstPersonWeapon* OwnedWeapon = FindWeaponOfType(Weapon);
	
	// 角色未拥有这一武器时，为其创建一把新武器
	if (!OwnedWeapon)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;
		
		AFirstPersonWeapon* AddedWeapon = GetWorld()->SpawnActor<AFirstPersonWeapon>(Weapon, GetActorTransform(), SpawnParams);
		
		if (AddedWeapon)
		{
			// 将新创建的武器添加到角色的持有武器列表
			OwnedWeapons.Add(AddedWeapon);
			
			if (CurrentWeapon)
			{
				CurrentWeapon->DeactivateWeapon();
			}
			
			CurrentWeapon = AddedWeapon;
			CurrentWeapon->ActivateWeapon();
		}
	}
}

void AFirstPersonCharacter::OnWeaponActivated(AFirstPersonWeapon* Weapon)
{
	// 更新子弹计数器
	//
	
	//
	GetFirstPersonMesh()->SetAnimInstanceClass(Weapon->GetFirstPersonAnimInstanceClass());
	GetMesh()->SetAnimInstanceClass(Weapon->GetThirdPersonAnimInstanceClass());
}

void AFirstPersonCharacter::OnWeaponDeactivated(AFirstPersonWeapon* Weapon)
{
	// unused
}

void AFirstPersonCharacter::OnSemiWeaponRefire()
{
	// unused
}

AFirstPersonWeapon* AFirstPersonCharacter::FindWeaponOfType(TSubclassOf<AFirstPersonWeapon> WeaponClass) const
{
	for (AFirstPersonWeapon* Weapon : OwnedWeapons)
	{
		if (Weapon->IsA(WeaponClass))
		{
			return Weapon;
		}
	}
	
	return nullptr;
}

void AFirstPersonCharacter::Die()
{
	// 取消激活所有武器
	if (IsValid(CurrentWeapon))
	{
		CurrentWeapon->DeactivateWeapon();
	}
	
	// 停止角色移动
	GetCharacterMovement()->StopMovementImmediately();
	
	// 屏蔽角色输入
	DisableInput(nullptr);
	
	// 调用蓝图事件处理角色的死亡逻辑
	BP_OnDeath();
	
	// 角色读秒复活
	GetWorld()->GetTimerManager().SetTimer(
		RespawnTimer,
		this,
		&AFirstPersonCharacter::OnRespawn,
		RespawnTime,
		false
	);
}

void AFirstPersonCharacter::OnRespawn()
{
	Destroy();
}
