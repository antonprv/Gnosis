// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

#include "Engine/GameInstance.h"

#include "Gnosis/View/Graphics/Interfaces/DisplayScaler.h"

#include "GnosisGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class GNOSIS_API UGnosisGameInstance : public UGameInstance, public IDisplayScaler
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	virtual void SetScreenScaling(UPARAM(ref) const int32& ScreenPercentage, UPARAM(ref) const bool& bIsTSRActive) override;

protected:
	virtual void OnStart();
	
private:
	int32 DefaultScaling {100};
	bool bDefaultTSR {false};

	static void SetLowScalability();
	static void SetMaxFPS(int32 MaxFPS);
};
