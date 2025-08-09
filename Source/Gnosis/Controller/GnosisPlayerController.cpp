// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "Controller/GnosisPlayerController.h"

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
}

void AGnosisPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGnosisPlayerController::MoveTank);
		Input->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AGnosisPlayerController::RotateTank);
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


void AGnosisPlayerController::MoveTank(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		OnPlayerMove.Broadcast(Instance.GetValue().Get<float>());
		UE_LOG(LogTemp, Log, TEXT("Move value: %f"), Instance.GetValue().Get<float>())
	}
}

void AGnosisPlayerController::RotateTank(const FInputActionInstance& Instance)
{
	if (Instance.GetValue().GetValueType() == EInputActionValueType::Axis1D && GetWorld())
	{
		OnPlayerRotate.Broadcast(Instance.GetValue().Get<float>());
	}
}

void AGnosisPlayerController::Fire(const FInputActionInstance& Instance)
{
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

	OnPlayerLookControlMesh.Broadcast(HitResult.Location);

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