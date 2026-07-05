// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BlueCharacter.generated.h"


class UInputAction;
struct FInputActionValue;
class UCameraComponent;
class USpringArmComponent;
class USkeletalMeshComponent;
class UStaticMeshComponent;



UCLASS()
class MYFPS_API ABlueCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABlueCharacter();


	// 添加相机
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueComponent")
	UCameraComponent* BlueCamera;
	// 添加弹簧臂
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueComponent")
	USpringArmComponent* BlueSpringArm;
	// 添加骨骼网格体
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueComponent")
	USkeletalMeshComponent* ArmComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueComponent")
	USkeletalMeshComponent* GunComponent;
	// 添加静态网格体
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueComponent")
	UStaticMeshComponent* Magazine;


	// 动作
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueInput")
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueInput")
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlueInput")
	UInputAction* LookAction;

	//移动函数
	void Move(const FInputActionValue& Value );
	//look函数
	void Look(const FInputActionValue& Value);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
