// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BluePlayerController.generated.h"

class UInputMappingContext;

/**
 * 
 */
UCLASS()
class MYFPS_API ABluePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "BlueInput")
	UInputMappingContext* InputMappingContext_B;

	virtual void BeginPlay() override;
};
