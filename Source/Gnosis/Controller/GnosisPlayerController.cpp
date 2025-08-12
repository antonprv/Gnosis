// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "GnosisPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"

#if !UE_BUILD_SHIPPING
#include "DrawDebugHelpers.h"
#endif


void AGnosisPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LP = GetLocalPlayer())
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			Subsystem->AddMappingContext(InputMappingContext, 0);

	if (GetPawn()->GetClass()->ImplementsInterface(UPlayablePawn::StaticClass()))
	{
		PlayablePawn = Cast<IPlayablePawn>(GetPawn());
	}
}

void AGnosisPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGnosisPlayerController::Move);
		Input->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AGnosisPlayerController::Rotate);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGnosisPlayerController::Look);
		Input->BindAction(FireAction, ETriggerEvent::Started, this, &AGnosisPlayerController::Fire);
	}

}


void AGnosisPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (InputMappingContext)
		{
			Subsystem->RemoveMappingContext(InputMappingContext);
		}
	}

	Super::EndPlay(EndPlayReason);
}


void AGnosisPlayerController::Move(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		PlayablePawn->MovePawn(Instance.GetValue().Get<float>());
	}
}

void AGnosisPlayerController::Rotate(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		PlayablePawn->RotatePawn(Instance.GetValue().Get<float>());
	}
}

void AGnosisPlayerController::Fire(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Boolean && GetWorld())
	{
		PlayablePawn->Fire(Instance.GetValue().Get<bool>());
	}
}

void AGnosisPlayerController::Look(const FInputActionInstance& Instance)
{
	switch (LookControl)
	{
	case ELookControlType::ControlMesh:
		LookControlMesh();
		break;
	case ELookControlType::ControlCamera:
		break;
	default:
		break;
	}
}

void AGnosisPlayerController::LookControlMesh()
{
	FHitResult HitResult {};
	GetHitResultUnderCursor(ECC_Visibility, false, HitResult);

	PlayablePawn->OnMouseRotation(HitResult.Location);

#if !UE_BUILD_SHIPPING
	if (bShouldDrawDebugHitSphere)
	{
		DebugLookControlMesh(HitResult.Location);
	}
#endif
}

void AGnosisPlayerController::DebugLookControlMesh(const FVector & TraceLocation) const
{
	DrawDebugSphere(
		GetWorld(),
		TraceLocation,
		30.f,
		16,
		FColor::Emerald
	);
}