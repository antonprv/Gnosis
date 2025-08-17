// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "TankPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "Controller/GnosisPlayerController.h"

#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"

#include "Model/Utilities/GnosisUtils.h"


ATankPawn::ATankPawn()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Spring Arm"));
	SpringArm->SetupAttachment(BaseMesh);
	TankCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("Tank Camera"));
	TankCamera->SetupAttachment(SpringArm);

	CollisionCapsule->BodyInstance.LinearDamping = LinearDamp;
	CollisionCapsule->BodyInstance.AngularDamping = AngularDamp;
}


void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	CollisionCapsule->SetCanEverAffectNavigation(false);
	CollisionCapsule->SetWalkableSlopeOverride(FWalkableSlopeOverride(EWalkableSlopeBehavior::WalkableSlope_Increase, 45.f));

	BaseMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ATankPawn::MovePawn(const float& InputValue)
{
	if (FMath::Abs(InputValue) > KINDA_SMALL_NUMBER)
	{
		FVector Force = GetActorForwardVector() * InputValue * MoveForce;
		CollisionCapsule->AddForce(Force, NAME_None, true);
	}
}

void ATankPawn::RotatePawn(const float& InputValue)
{
	FRotator Rotation{ FRotator::ZeroRotator };
	Rotation.Yaw = InputValue * TurnSpeed;

	AddActorLocalRotation(Rotation, true);
}

void ATankPawn::OnMouseRotation(const FVector& InputValue)
{
	RotateHeadMesh(InputValue);
}

void ATankPawn::Fire(const bool& bIsFiring)
{
	if (bIsFiring)
	{
		SpawnProjectile();
	}
}

void ATankPawn::TakeDamage()
{
	UE_LOG(LogTemp, Display, TEXT("Tank took damage!"))
}
