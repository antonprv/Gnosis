// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "View/Pawns/BasePawn.h"
#include "Model/PawnParameters/TurretDefaultParams.h"
#include "Model/PawnParameters/Actors/TurretDiscoveryTriggerActor.h"
#include "TurretPawn.generated.h"

/**
 * 
 */
UCLASS()
class GNOSIS_API ATurretPawn : public ABasePawn
{
	GENERATED_BODY()

public:
	ATurretPawn();
	
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret rotation")
	float RotationSpeed {FTurretDefaultParams::DEFAULT_RotationSpeed};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bIsDebugTraceEnabled {false};

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY()
	class ATankPawn* TankPawn {nullptr};
	UPROPERTY()
	EPlayerTransition PlayerTransition { EPlayerTransition::OutsideTrigger };

	UPROPERTY()
	TArray<AActor*> FoundTriggerActors {};

	UFUNCTION()
	void HandleOnPlayerEnter();
	UFUNCTION()
	void HandleOnPlayerExit();

	void RotateHead();
	void TracePlayerPawn();
	void DebugTrace();
};
