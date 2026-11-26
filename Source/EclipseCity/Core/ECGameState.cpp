// Copyright Eclipse City Project. All Rights Reserved.

#include "Core/ECGameState.h"

#include "Net/UnrealNetwork.h"
#include "Utilities/ECTags.h"

AECGameState::AECGameState()
{
	ActiveWeatherTag = ECTags::WeatherClear();
}

void AECGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AECGameState, TimeOfDay);
	DOREPLIFETIME(AECGameState, ActiveWeatherTag);
	DOREPLIFETIME(AECGameState, ActiveDistrictTag);
}
