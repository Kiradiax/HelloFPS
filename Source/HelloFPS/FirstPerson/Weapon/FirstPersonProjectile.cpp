// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPerson/Weapon/FirstPersonProjectile.h"
#include "FirstPerson/FirstPersonCharacter.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AFirstPersonProjectile::AFirstPersonProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// 创建碰撞箱组件
	RootComponent = CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Collision Component"));

	CollisionComponent->SetSphereRadius(16.0f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Block);
	CollisionComponent->CanCharacterStepUpOn = ECanBeCharacterBase::ECB_No;

	// 创建子弹运动组件
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement"));
	
	ProjectileMovement->InitialSpeed = 3000.0f;
	ProjectileMovement->MaxSpeed = 3000.0f;
	ProjectileMovement->bShouldBounce = true;
	
	// 设置默认伤害类型
	HitDamageType = UDamageType::StaticClass();
}

// Called when the game starts or when spawned
void AFirstPersonProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	// 子弹的碰撞箱检测需要忽略自身
	CollisionComponent->IgnoreActorWhenMoving(GetInstigator(), true);
}

void AFirstPersonProjectile::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	// 清空计时器
	GetWorld()->GetTimerManager().ClearTimer(DestructionTimer);
}

void AFirstPersonProjectile::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bHit)
	{
		return;
	}
	
	bHit = true;
	
	// 暂时禁用子弹的碰撞
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	if (bExplodeOnHit)
	{
		// 爆炸处理
		ExplosionCheck(GetActorLocation());
	}
	else
	{
		// 单发子弹命中处理
		ProcessHit(Other, OtherComp, Hit.ImpactPoint, -Hit.ImpactNormal);
	}
	
	// 其他特殊效果交由蓝图处理
	BP_OnProjectileHit(Hit);
	
	// 检测子弹是否需要延时销毁
	if (DeferredDestructionTime > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(
			DestructionTimer,
			this,
			&AFirstPersonProjectile::OnDeferredDestruction,
			DeferredDestructionTime,
			false
		);
	}
	else
	{
		// 立即销毁
		Destroy();
	}
}

void AFirstPersonProjectile::ExplosionCheck(const FVector& ExplosionCenter)
{
	// 对与爆炸球形范围重叠的角色造成伤害
	TArray<FOverlapResult> Overlaps;
	
	FCollisionShape OverlapShape;
	OverlapShape.SetSphere(ExplosionRadius);
	
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	if (!bDamageOwner)
	{
		QueryParams.AddIgnoredActor(GetInstigator());
	}
	
	GetWorld()->OverlapMultiByObjectType(Overlaps, ExplosionCenter, FQuat::Identity, ObjectParams, OverlapShape, QueryParams);

	TArray<AActor*> DamagedActors;
	
	// 生成受爆炸影响的角色列表
	for (const FOverlapResult& CurrentOverlap : Overlaps)
	{
		// 使用列表维护受到爆炸伤害的角色，确保其唯一性
		if (DamagedActors.Find(CurrentOverlap.GetActor()) == INDEX_NONE)
		{
			DamagedActors.Add(CurrentOverlap.GetActor());
			
			// 产生爆炸推力（离心力）
			const FVector& ExplosionDir = CurrentOverlap.GetActor()->GetActorLocation() - GetActorLocation();
			ProcessHit(CurrentOverlap.GetActor(), CurrentOverlap.GetComponent(), GetActorLocation(), ExplosionDir.GetSafeNormal());
		}
	}
}

void AFirstPersonProjectile::ProcessHit(AActor* HitActor, UPrimitiveComponent* HitComp, const FVector& HitLocation, const FVector& HitDirection)
{
	// 处理击中效果
	if (ACharacter* HitCharacter = Cast<ACharacter>(HitActor))
	{
		// 忽略武器的持有者以及不可攻击对象
		if (HitCharacter != GetOwner() || bDamageOwner)
		{
			UGameplayStatics::ApplyDamage(HitCharacter, HitDamage, GetInstigator()->GetController(), this, HitDamageType);
		}
	}
	
	// 如果是场地中的可交互物体，则单纯施加冲击力
	if (HitComp->IsSimulatingPhysics())
	{
		HitComp->AddImpulseAtLocation(HitDirection * PhysicsForce, HitLocation);
	}
}

void AFirstPersonProjectile::OnDeferredDestruction()
{
	Destroy();
}

// Called every frame
void AFirstPersonProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

