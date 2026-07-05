// Fill out your copyright notice in the Description page of Project Settings.


#include "BluePlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

void ABluePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(InputMappingContext_B, 0);
	}
}