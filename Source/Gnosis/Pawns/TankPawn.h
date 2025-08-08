// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "TankPawn.generated.h"

/**
 * 
 */
struct FInputActionInstance;

UCLASS()
class GNOSIS_API ATankPawn : public ABasePawn
{
	GENERATED_BODY()

public:
	ATankPawn();

protected:
	virtual void BeginPlay();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

public:

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* InputMappingContext {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* FireAction {nullptr};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* LookAction{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* RotateAction{ nullptr };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float MoveSpeed { 600.f };
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float TurnSpeed { 100.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveForce { 20000.0f };


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class USpringArmComponent* SpringArm {nullptr};
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class UCameraComponent* TankCamera {nullptr};

private:
	
	void MoveTank(const FInputActionInstance& Instance);
	void RotateTank(const FInputActionInstance& Instance);
	void Fire(const FInputActionInstance& Instance);
	void Look(const FInputActionInstance& Instance);
};
