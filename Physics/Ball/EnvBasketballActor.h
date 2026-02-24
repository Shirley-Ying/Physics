// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnvBasketballActor.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;
class APawn;

UCLASS()
class PHYSICS_API AEnvBasketballActor : public AActor {
	GENERATED_BODY()

public:
	AEnvBasketballActor();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USphereComponent* SphereComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UProjectileMovementComponent* ProjectileMovement;

	// 可视化网格（默认不参与碰撞）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* MeshComponent;

	// 球体半径（厘米）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Collision", meta=(ClampMin="1.0"))
	float SphereRadius = 24.0f;

	// 初速度大小（厘米/秒），当 InitialVelocity 近似为 0 时生效
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile", meta=(ClampMin="0.0"))
	float InitialSpeed = 1200.0f;

	// 初速度（世界空间，厘米/秒），用于快速测试投掷方向与力度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile")
	FVector InitialVelocity = FVector(1200.0f, 0.0f, 200.0f);

	// 最大速度限制（厘米/秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile", meta=(ClampMin="0.0"))
	float MaxSpeed = 2000.0f;

	// 是否让朝向跟随速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile")
	bool bRotationFollowsVelocity = true;

	// 是否启用重力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile")
	bool bEnableGravity = true;

	// 反弹系数（0-1）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce", meta=(ClampMin="0.0", ClampMax="1.0"))
	float Bounciness = 0.8f;

	// 反弹时的摩擦（影响切向速度衰减）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce", meta=(ClampMin="0.0"))
	float Friction = 0.05f;

	// 是否基于撞击角度调整摩擦（更接近“滑动/滚动”退化效果）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce")
	bool bBounceAngleAffectsFriction = true;

	// 低于该速度时停止投掷物模拟（厘米/秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce", meta=(ClampMin="0.0"))
	float BounceVelocityStopSimulatingThreshold = 5.0f;

	// 低于该法线速度（厘米/秒）时，不再产生明显反弹，转为沿表面滑动
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce", meta=(ClampMin="0.0"))
	float MinNormalBounceSpeed = 80.0f;

	// 判断“地面类法线”的阈值（与世界上方向的点乘，0-1）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounce", meta=(ClampMin="0.0", ClampMax="1.0"))
	float GroundNormalThreshold = 0.7f;

	// 玩家撞击时给予小球的速度大小（厘米/秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PawnHit", meta=(ClampMin="0.0"))
	float PawnHitSpeed = 1200.0f;

	// 玩家撞击时速度的固定 Z 分量（厘米/秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PawnHit")
	float PawnHitUpSpeed = 300.f;

protected:
	UFUNCTION()
	void HandleProjectileBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity);

	UFUNCTION()
	void HandleSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	                     UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// private:
	// 	void ApplyProjectileSettings();
};
