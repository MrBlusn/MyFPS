// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueCharacter.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"


// Sets default values
ABlueCharacter::ABlueCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 生成组件，并调整位置
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	//手臂
	ArmComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Arm"));
	ArmComponent->SetOnlyOwnerSee(true);
	ArmComponent->SetupAttachment(GetCapsuleComponent());
	ArmComponent->SetRelativeLocation(FVector(0, 0.f, -130));
	ArmComponent->SetRelativeRotation(FRotator(0, -90, 0));
	ArmComponent->bCastDynamicShadow = false;
	ArmComponent->CastShadow = false;

	//相机
	BlueCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("BlueCamera"));
	BlueCamera->SetupAttachment(ArmComponent, TEXT("head"));
	BlueCamera->SetRelativeLocation(FVector(3, 0.f, 0.f));
	BlueCamera->SetRelativeRotation(FRotator(0, 90, -90));
	BlueCamera->bUsePawnControlRotation = false;


	//枪械
	GunComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Gun"));
	GunComponent->SetupAttachment(ArmComponent, TEXT("hand_r"));
	GunComponent->SetRelativeLocation(FVector(-11, 2, 8));
	GunComponent->SetRelativeRotation(FRotator(0, 109, 10));
	//弹夹
	Magazine = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Magazine"));
	Magazine->SetupAttachment(GunComponent, TEXT("Magazine"));

}



void ABlueCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller)
	{
		UE_LOG(LogTemp, Warning, TEXT("Move"));
		FRotator ControllerRotation = GetControlRotation();
		AddMovementInput(GetActorForwardVector(), MovementVector.X);
		AddMovementInput(GetActorRightVector(), MovementVector.Y);
	}

}

void ABlueCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (Controller)
	{	
		AddControllerPitchInput(LookAxisVector.Y);
		AddControllerYawInput(LookAxisVector.X);
	}
}

// Called when the game starts or when spawned
void ABlueCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABlueCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FRotator NewRotation = GetControlRotation();
	FRotator CurrentRotation = ArmComponent->GetComponentRotation();
	CurrentRotation.Roll = NewRotation.Pitch;
	//CurrentRotation.Yaw = NewRotation.Yaw;
	ArmComponent->SetWorldRotation(CurrentRotation);
}

// Called to bind functionality to input
void ABlueCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABlueCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABlueCharacter::Look);
	}

}