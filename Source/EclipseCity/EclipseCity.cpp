// Copyright Eclipse City Project. All Rights Reserved.

#include "EclipseCity.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogEclipseCity);
DEFINE_LOG_CATEGORY(LogECPlayer);
DEFINE_LOG_CATEGORY(LogECVehicle);
DEFINE_LOG_CATEGORY(LogECNPC);
DEFINE_LOG_CATEGORY(LogECTraffic);
DEFINE_LOG_CATEGORY(LogECWorld);
DEFINE_LOG_CATEGORY(LogECMission);
DEFINE_LOG_CATEGORY(LogECDialogue);
DEFINE_LOG_CATEGORY(LogECSave);

// Minimal module implementation. Most gameplay lives in subsystems/actors,
// not in a monolithic module class (§1.3, §18.1).
class FEclipseCityModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		UE_LOG(LogEclipseCity, Log, TEXT("Eclipse City module started."));
	}

	virtual void ShutdownModule() override
	{
		UE_LOG(LogEclipseCity, Log, TEXT("Eclipse City module shut down."));
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FEclipseCityModule, EclipseCity, "EclipseCity");
