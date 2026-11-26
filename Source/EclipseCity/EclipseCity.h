// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Central log categories for the Eclipse City project.
// Declared in EclipseCity.cpp; use EC_LOG(LogEC<X>, ...) or category directly.
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogEclipseCity, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECPlayer, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECVehicle, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECNPC, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECTraffic, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECWorld, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECMission, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECDialogue, Log, All);
ECLIPSECITY_API DECLARE_LOG_CATEGORY_EXTERN(LogECSave, Log, All);

// Project-wide compile-time tuning knobs.
namespace EclipseCity
{
	// Initial playable vertical-slice region, in world centimeters (§3.2).
	// ~800m across a compact, highly detailed district.
	constexpr float VerticalSliceRadiusCm = 40000.f;

	// Scalability default (LOW/MEDIUM/HIGH/ULTRA -> indices 0..3).
	constexpr int32 DefaultScalabilityTier = 1;
}
