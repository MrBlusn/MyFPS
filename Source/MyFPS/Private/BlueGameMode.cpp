// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueGameMode.h"
#include "BlueCharacter.h"
#include "BluePlayerController.h"

ABlueGameMode::ABlueGameMode()
{	
	//设置默认角色和玩家控制器
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	DefaultPawnClass = ABlueCharacter::StaticClass();
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	PlayerControllerClass = ABluePlayerController::StaticClass();
}

