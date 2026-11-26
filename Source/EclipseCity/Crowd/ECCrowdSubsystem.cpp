// Copyright Eclipse City Project. All Rights Reserved.

#include "Crowd/ECCrowdSubsystem.h"

#include "EclipseCity.h"

void UECCrowdSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	bInitialized = false;
}

void UECCrowdSubsystem::InitializeCrowd()
{
	bInitialized = true;
	UE_LOG(LogEclipseCity, Log,
		TEXT("Crowd subsystem initialized (max %d members, density %.2f). "
			 "Mass entity config + spawner assets are authored in-editor."),
		MaxCrowdMembers, DensityMultiplier);
}
