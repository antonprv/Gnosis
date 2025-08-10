// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

#include "BasePawn.h"
#include "Model/TankDefaultParams.h"

#include "TankPawn.generated.h"

/**
 * 
 */


UCLASS()
class GNOSIS_API ATankPawn : public ABasePawn
{
	GENERATED_BODY()

public:
	ATankPawn();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float TurnSpeed { TankDefaultParams::DEFAULT_TurnSpeed };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveForce { TankDefaultParams::DEFAULT_MoveForce };

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class USpringArmComponent* SpringArm {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class UCameraComponent* TankCamera {nullptr};

private:
	UFUNCTION()
	void MovePawn(float MoveValue);
	UFUNCTION()
	void RotatePawn(float RotateValue);
	UFUNCTION()
	void RotateHead(FVector LoookLocation);

	float LinearDamp{ TankDefaultParams::DEFAULT_LinearDamp };
	float AngularDamp{ TankDefaultParams::DEFAULT_AngularDanp };

	class AGnosisPlayerController* TankController {nullptr};
};
