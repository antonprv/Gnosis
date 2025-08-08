// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TankPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"


ATankPawn::ATankPawn()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Spring Arm"));
	SpringArm->SetupAttachment(BaseMesh);
	TankCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("Tank Camera"));
	TankCamera->SetupAttachment(SpringArm);
}

// Called to bind functionality to input
void ATankPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
				PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	if (UEnhancedInputComponent * Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATankPawn::MoveTank);
		Input->BindAction(RotateAction, ETriggerEvent::Triggered, this, &ATankPawn::RotateTank);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATankPawn::Look);
		Input->BindAction(FireAction, ETriggerEvent::Started, this, &ATankPawn::Fire);
	}
}

void ATankPawn::MoveTank(const FInputActionInstance& Instance)
{
}

void ATankPawn::RotateTank(const FInputActionInstance& Instance)
{
}

void ATankPawn::Fire(const FInputActionInstance& Instance)
{
}

void ATankPawn::Look(const FInputActionInstance& Instance)
{
}
