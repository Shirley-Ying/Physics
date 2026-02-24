// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TestController.generated.h"

/**
 * 
 */
UCLASS()
class PHYSICS_API ATestController : public APlayerController {
	GENERATED_BODY()

	virtual void SetupInputComponent() override;

	void DoSomething();


	UPROPERTY(ReplicatedUsing = OnRep_Var1)
	float Var1;

	UFUNCTION(BlueprintCallable)
	void OnRep_Var1();


	UFUNCTION(Reliable, Client, BlueprintCallable)
	void RPC1_Reliable();

	UFUNCTION(Unreliable, Client, BlueprintCallable)
	void RPC2_UnReliable();

	UFUNCTION(Unreliable, NetMulticast, BlueprintCallable)
	void RPC3_Multi_UnReliable();

	UFUNCTION(Reliable, NetMulticast, BlueprintCallable)
	void RPC4_Multi_Reliable();

	UFUNCTION(Reliable, Server, BlueprintCallable)
	void Test();
};
