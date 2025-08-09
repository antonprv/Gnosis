// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GnosisGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class GNOSIS_API AGnosisGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGnosisGameModeBase();

	UFUNCTION(BlueprintCallable, meta = (ToolTip = "Get current TSR state"))
	bool GetIsTSREnabled();
	UFUNCTION(BlueprintCallable, meta = (ToolTip = "Get current Screen Percentage"))
	int32 GetScreenPercentage();

	UFUNCTION(BlueprintCallable, meta = (ToolTip = "Set TSR state for the current level"))
	void SetIsTSREnabled(UPARAM(ref) const bool& bShouldEnableTSR);
	UFUNCTION(BlueprintCallable, meta = (ToolTip = "Set Screen Percentage for the current level"))
	void SetScreenPercentage(UPARAM(ref) const int32& TargetPercentage);

protected:
	virtual void BeginPlay();

private:
	bool bIsTSREnabled {false};
	int32 ScreenPercentage {100};

	UFUNCTION(BlueprintCallable)
	void SetScreenScaling();
};