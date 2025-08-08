// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "GnosisGameInstance.h"

#include "GameFramework\GameUserSettings.h"


void UGnosisGameInstance::OnStart()
{
	Super::OnStart();

	SetLowScalability();
	SetMaxFPS(100);
	SetScreenScaling(DefaultScaling, bDefaultTSR);
}


void UGnosisGameInstance::SetLowScalability()
{
	if (GEngine)
	{
		if (UGameUserSettings* Settings = GEngine->GetGameUserSettings())
		{
			// Set all scalability settings to low (0)
			Settings->ScalabilityQuality.AntiAliasingQuality = 0;
			Settings->ScalabilityQuality.EffectsQuality = 0;
			Settings->ScalabilityQuality.PostProcessQuality = 1;
			Settings->ScalabilityQuality.ShadowQuality = 0;
			Settings->ScalabilityQuality.TextureQuality = 0;
			Settings->ScalabilityQuality.ViewDistanceQuality = 0;

			// Apply and save the settings
			Settings->ApplyNonResolutionSettings();
			Settings->SaveSettings();
		}
	}
}


void UGnosisGameInstance::SetMaxFPS(int32 MaxFPS)
{
	if (GEngine)
	{
		GEngine->SetMaxFPS(MaxFPS);
	}
}

void UGnosisGameInstance::SetScreenScaling(UPARAM(ref) const int32& ScreenPercentage, UPARAM(ref) const bool& bIsTSRActive)
{
	if (GEngine && GEngine->GameViewport)
	{
		// Set the screen percentage (resolution fraction) via console variable
		FString Command = FString::Printf(TEXT("r.ScreenPercentage %d"), ScreenPercentage);
		GEngine->GameViewport->Exec(nullptr, *Command, *GLog);

		Command = FString::Printf(TEXT("r.TSR.Enable %d"), bIsTSRActive? 1 : 0);
		GEngine->GameViewport->Exec(nullptr, *Command, *GLog);
	}
}