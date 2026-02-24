// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvBasketballActor.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Pawn.h"

AEnvBasketballActor::AEnvBasketballActor() {
	PrimaryActorTick.bCanEverTick = false;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SetRootComponent(SphereComponent);
	SphereComponent->InitSphereRadius(SphereRadius);
	SphereComponent->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SphereComponent->SetSimulatePhysics(false);
	SphereComponent->SetEnableGravity(bEnableGravity);
	SphereComponent->SetNotifyRigidBodyCollision(true);
	SphereComponent->OnComponentHit.AddDynamic(this, &AEnvBasketballActor::HandleSphereHit);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SphereComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(SphereComponent);
	ProjectileMovement->InitialSpeed = InitialSpeed;
	ProjectileMovement->MaxSpeed = MaxSpeed;
	ProjectileMovement->bRotationFollowsVelocity = bRotationFollowsVelocity;
	ProjectileMovement->bShouldBounce = true;
	ProjectileMovement->bBounceAngleAffectsFriction = bBounceAngleAffectsFriction;
	ProjectileMovement->Bounciness = Bounciness;
	ProjectileMovement->Friction = Friction;
	ProjectileMovement->BounceVelocityStopSimulatingThreshold = BounceVelocityStopSimulatingThreshold;
	ProjectileMovement->ProjectileGravityScale = bEnableGravity ? 1.0f : 0.0f;
}

void AEnvBasketballActor::BeginPlay() {
	Super::BeginPlay();

	// ApplyProjectileSettings();

	if (ProjectileMovement) {
		// 如果提供了初速度，直接用于测试；否则使用朝向 * 初速度
		ProjectileMovement->Velocity = InitialVelocity;
		// ProjectileMovement->OnProjectileBounce.AddDynamic(this, &AEnvBasketballActor::HandleProjectileBounce);
	}
}

void AEnvBasketballActor::HandleProjectileBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity) {
	if (!ProjectileMovement) {
		return;
	}

	const FVector ImpactNormal = ImpactResult.ImpactNormal.GetSafeNormal();
	const float UpDot = FVector::DotProduct(ImpactNormal, FVector::UpVector);
	if (UpDot < GroundNormalThreshold) {
		return;
	}

	// 计算法线方向速度分量，过低则消除反弹，只保留切向滑动
	const float NormalSpeed = FVector::DotProduct(-ImpactVelocity, ImpactNormal);
	if (NormalSpeed >= MinNormalBounceSpeed) {
		return;
	}

	const FVector TangentVelocity = ImpactVelocity + ImpactNormal * NormalSpeed;
	ProjectileMovement->Velocity = TangentVelocity;
}

void AEnvBasketballActor::HandleSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
                                          UPrimitiveComponent* OtherComp, FVector NormalImpulse,
                                          const FHitResult& Hit) {
	if (!ProjectileMovement || !OtherActor || OtherActor == this) {
		return;
	}

	if (!OtherActor->IsA<APawn>()) {
		return;
	}

	const FVector Direction = (GetActorLocation() - OtherActor->GetActorLocation()).GetSafeNormal();
	if (Direction.IsNearlyZero()) {
		return;
	}

	// 玩家撞击时，速度方向为 玩家 -> 小球
	FVector NewVelocity = Direction * PawnHitSpeed;
	NewVelocity.Z = PawnHitUpSpeed;
	ProjectileMovement->Velocity = NewVelocity;
	// StopSimulating 会把 UpdatedComponent 置空，必须重新绑定并激活
	ProjectileMovement->SetUpdatedComponent(SphereComponent);
	ProjectileMovement->SetComponentTickEnabled(true);
	ProjectileMovement->Activate(true);
	ProjectileMovement->UpdateComponentVelocity();
}
