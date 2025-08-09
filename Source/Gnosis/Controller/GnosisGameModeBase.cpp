// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.


#include "GnosisGameModeBase.h"

#include "Gnosis/View/Graphics/Interfaces/DisplayScaler.h"


AGnosisGameModeBase::AGnosisGameModeBase()
{
	PrimaryActorTick.bCanEverTick = false;
}


bool AGnosisGameModeBase::GetIsTSREnabled()
{
	return bIsTSREnabled;
}

int32 AGnosisGameModeBase::GetScreenPercentage()
{
	return ScreenPercentage;
}

void AGnosisGameModeBase::SetIsTSREnabled(UPARAM(ref) const bool& bShouldEnableTSR)
{
	bIsTSREnabled = bShouldEnableTSR;
}

void AGnosisGameModeBase::SetScreenPercentage(UPARAM(ref) const int32& TargetPercentage)
{
	if(TargetPercentage >= 40)
	{
		ScreenPercentage = TargetPercentage;
	}
	else if (TargetPercentage < 40)
	{
		ScreenPercentage = 40;
	}
}


void AGnosisGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SetScreenScaling();
}


void AGnosisGameModeBase::SetScreenScaling()
{
	UGameInstance* GameInstance = GetGameInstance();
	
	if (IDisplayScaler* DisplayScaler = Cast<IDisplayScaler>(GameInstance))
	{
		DisplayScaler->SetScreenScaling(ScreenPercentage, bIsTSREnabled);
	}
}