// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TankPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "Controller/GnosisPlayerController.h"

#include "Kismet/GameplayStatics.h"

#include "Model\GnosisUtils.h"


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

	TankController = DEBUG_CAST_LOG(AGnosisPlayerController, GetController());
	if (TankController)
	{
		TankController->OnPlayerMove.AddDynamic(this, &ATankPawn::MovePawn);
		TankController->OnPlayerRotate.AddDynamic(this, &ATankPawn::RotatePawn);
	}

	CollisionCapsule->SetCanEverAffectNavigation(false);
	CollisionCapsule->SetWalkableSlopeOverride(FWalkableSlopeOverride(EWalkableSlopeBehavior::WalkableSlope_Increase, 45.f));

	BaseMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ATankPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (TankController)
	{
		TankController->OnPlayerMove.RemoveDynamic(this, &ATankPawn::MovePawn);
		TankController->OnPlayerRotate.RemoveDynamic(this, &ATankPawn::RotatePawn);
	}

	Super::EndPlay(EndPlayReason);
}


void ATankPawn::MovePawn(float MoveValue)
{
	if (MoveValue > KINDA_SMALL_NUMBER)
	{
		FVector Force = GetActorForwardVector() * MoveValue * MoveForce;
		CollisionCapsule->AddForce(Force, NAME_None, true);
	}
}

void ATankPawn::RotatePawn(float RotateValue)
{
	FRotator Rotation { FRotator::ZeroRotator };
	Rotation.Yaw = RotateValue * TurnSpeed;
	
	AddActorLocalRotation(Rotation, true);
}

