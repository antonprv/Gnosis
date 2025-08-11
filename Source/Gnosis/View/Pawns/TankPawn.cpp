// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TankPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "Controller/GnosisPlayerController.h"

#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"

#include "Model/PawnParameters/TankDefaultParams.h"
#include "Model/Utilities/GnosisUtils.h"


ATankPawn::ATankPawn()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Spring Arm"));
	SpringArm->SetupAttachment(BaseMesh);
	TankCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("Tank Camera"));
	TankCamera->SetupAttachment(SpringArm);

	CollisionCapsule->BodyInstance.LinearDamping = FTankDefaultParams::DEFAULT_LinearDamp;
	CollisionCapsule->BodyInstance.AngularDamping = FTankDefaultParams::DEFAULT_AngularDanp;

	TurnSpeed = FTankDefaultParams::DEFAULT_TurnSpeed;
	MoveForce = FTankDefaultParams::DEFAULT_MoveForce;

}


void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	TankController = DEBUG_CAST_LOG(AGnosisPlayerController, GetController());
	if (TankController)
	{
		TankController->OnPlayerMove.AddDynamic(this, &ATankPawn::MovePawn);
		TankController->OnPlayerRotate.AddDynamic(this, &ATankPawn::RotatePawn);
		TankController->OnPlayerLookControlMesh.AddDynamic(this, &ATankPawn::RotateHead);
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
		TankController->OnPlayerLookControlMesh.RemoveDynamic(this, &ATankPawn::RotateHead);
	}

	Super::EndPlay(EndPlayReason);
}


void ATankPawn::MovePawn(float MoveValue)
{
	if (FMath::Abs(MoveValue) > KINDA_SMALL_NUMBER)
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


void ATankPawn::RotateHead(FVector LoookLocation)
{
	RotateHeadMesh(LoookLocation);
}
