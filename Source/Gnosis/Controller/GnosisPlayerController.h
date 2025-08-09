// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Delegates/DelegateCombinations.h"
#include "GnosisPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerMove, float, MoveValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerRotate, float, RotateValue);

struct FInputActionInstance;
UCLASS()
class GNOSIS_API AGnosisPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	// Called to bind functionality to input
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* InputMappingContext{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* FireAction{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* LookAction{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction{ nullptr };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* RotateAction{ nullptr };

	FOnPlayerMove OnPlayerMove;
	FOnPlayerRotate OnPlayerRotate;

private:
	void MoveTank(const FInputActionInstance& Instance);
	void RotateTank(const FInputActionInstance& Instance);
	void Fire(const FInputActionInstance& Instance);
	void Look(const FInputActionInstance& Instance);
	
};
