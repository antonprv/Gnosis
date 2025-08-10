// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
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
	float RotationSpeed {2.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bIsDebugTraceEnabled {false};

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	class ATankPawn* TankPawn {nullptr};

	void RotateHead();
	void TracePlayerPawn();

	void DebugTrace();
};
