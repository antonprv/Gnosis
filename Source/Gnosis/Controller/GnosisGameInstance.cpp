// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "GnosisGameInstance.h"
#include "Model/Settings/GraphicsSettings.h"


void UGnosisGameInstance::OnStart()
{
	Super::OnStart();

	FGraphicsSettings::SetLowScalability();
	FGraphicsSettings::SetMaxFPS(100);
	SetScreenScaling(DefaultScaling, bDefaultTSR);
}

void UGnosisGameInstance::SetScreenScaling(UPARAM(ref) const int32& ScreenPercentage, UPARAM(ref) const bool& bIsTSRActive)
{
	FGraphicsSettings::SetScreenScaling(ScreenPercentage, bIsTSRActive);
}