// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TankPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "Gnosis\Model\GnosisUtils.h"


ATankPawn::ATankPawn()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Spring Arm"));
	SpringArm->SetupAttachment(BaseMesh);
	TankCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("Tank Camera"));
	TankCamera->SetupAttachment(SpringArm);
}

void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	TankController = DEBUG_CAST_LOG(APlayerController, GetController());

	CollisionCapsule->SetCanEverAffectNavigation(false);
	CollisionCapsule->SetWalkableSlopeOverride(FWalkableSlopeOverride(EWalkableSlopeBehavior::WalkableSlope_Increase, 45.f));

	BaseMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ATankPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
				PlayerController->GetLocalPlayer()))
		{
			if (InputMappingContext)
			{
				Subsystem->RemoveMappingContext(InputMappingContext);
			}
		}
	}

	Super::EndPlay(EndPlayReason);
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
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		float MoveValue = Instance.GetValue().Get<float>();

		if (FMath::Abs(MoveValue) > KINDA_SMALL_NUMBER)
		{
			FVector ForceDirection = GetActorForwardVector() * MoveValue * MoveForce;
			CollisionCapsule->AddForce(ForceDirection, NAME_None, true);
		}
	}
}

void ATankPawn::RotateTank(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		float RotateValue = Instance.GetValue().Get<float>();

		FRotator Rotation {FRotator::ZeroRotator};
		Rotation.Yaw = RotateValue * TurnSpeed * GetWorld()->GetDeltaSeconds();

		AddActorLocalRotation(Rotation, true);
	}
}

void ATankPawn::Fire(const FInputActionInstance& Instance)
{
}

void ATankPawn::Look(const FInputActionInstance& Instance)
{
}
