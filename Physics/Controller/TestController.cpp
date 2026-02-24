// Fill out your copyright notice in the Description page of Project Settings.


#include "TestController.h"

#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

void ATestController::SetupInputComponent() {
	Super::SetupInputComponent();

	if (InputComponent) {
		InputComponent->BindAction("TestAction", IE_Pressed, this, &ATestController::DoSomething);
	}
}

void ATestController::DoSomething() {
	Test();
}


void ATestController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const {
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATestController, Var1);
}


void ATestController::OnRep_Var1() {
	UE_LOG(LogTemp, Log, TEXT("Shirley The Rep Var1 is %f"), Var1)
}


void ATestController::Test_Implementation() {
	Var1++;
	// RPC2_UnReliable();
	// RPC1_Reliable();
	RPC3_Multi_UnReliable();
	// RPC4_Multi_Reliable();
}

void ATestController::RPC1_Reliable_Implementation() {
	UE_LOG(LogTemp, Log, TEXT("Shirley The RPC1 Arrived"))
}


void ATestController::RPC2_UnReliable_Implementation() {
	UE_LOG(LogTemp, Log, TEXT("Shirley The UnReliable RPC2 Arrived"))
}

void ATestController::RPC3_Multi_UnReliable_Implementation() {
	UE_LOG(LogTemp, Log, TEXT("Shirley The MultiCast UnReliable RPC3 Arrived"))
}

void ATestController::RPC4_Multi_Reliable_Implementation() {
	UE_LOG(LogTemp, Log, TEXT("Shirley The MultiCast Reliable RPC4 Arrived"))
}
