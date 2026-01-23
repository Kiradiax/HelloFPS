// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPerson/Weapon/FirstPersonPickup.h"
#include "FirstPersonWeaponHolder.h"
#include "Components/SphereComponent.h"

// Sets default values
AFirstPersonPickup::AFirstPersonPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// 创建碰撞箱 root
	RootComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Root"));
	
	// 碰撞箱设置
	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Collision"));
	SphereCollision->SetupAttachment(RootComponent);
	
	SphereCollision->SetRelativeLocation(FVector(0.0f, 0.0f, 84.0f));
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereCollision->SetCollisionObjectType(ECC_WorldStatic);
	SphereCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	SphereCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SphereCollision->bFillCollisionUnderneathForNavmesh = true;
	
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AFirstPersonPickup::OnOverlap);
	
	// 创建并设置网格
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(SphereCollision);
	Mesh->SetCollisionProfileName(FName("NoCollision"));
}


void AFirstPersonPickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (FWpTableRow* WeaponData = WeaponType.GetRow<FWpTableRow>("Random Weapon Delivered"))
	{
		// 为拾取物生成网格贴图
		Mesh->SetStaticMesh(WeaponData->StaticMesh.LoadSynchronous());
	}
}

// Called when the game starts or when spawned
void AFirstPersonPickup::BeginPlay()
{
	Super::BeginPlay();
	
	if (FWpTableRow* WeaponData = WeaponType.GetRow<FWpTableRow>(FString()))
	{
		// 设置武器类别
		WeaponClass = WeaponData->WeaponToSpawn;
	}
}

void AFirstPersonPickup::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	// 清空计时器
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimer);
}

void AFirstPersonPickup::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 武器与实现了 WeaponHolder 接口的实体相撞时触发逻辑
	if (IFirstPersonWeaponHolder* WeaponHolder = Cast<IFirstPersonWeaponHolder>(OtherActor))
	{
		WeaponHolder->AddWeaponClass(WeaponClass);
		
		// 隐藏拾取物的网格、禁用碰撞箱，并停止 tick 活动
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);
		SetActorTickEnabled(false);
		
		// 进入重新生成环节
		GetWorld()->GetTimerManager().SetTimer(
			RespawnTimer,
			this,
			&AFirstPersonPickup::RespawnPickup,
			RespawnTime,
			false
		);
	}
}

void AFirstPersonPickup::RespawnPickup()
{
	// 取消网格隐藏，并调用对应的蓝图逻辑
	SetActorHiddenInGame(false);
	BP_OnRespawn();
}

void AFirstPersonPickup::FinishRespawn()
{
	// 允许碰撞和 tick
	SetActorEnableCollision(true);
	SetActorTickEnabled(true);
}

// Called every frame
void AFirstPersonPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

