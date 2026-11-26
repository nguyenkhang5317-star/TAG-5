// Copyright Eclipse City Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Convenience macro that prefixes the category and supports the standard UE
// variadic logging. Example: EC_LOG(LogECVehicle, Warning, TEXT("..."));
#define EC_LOG(CategoryName, Verbosity, Format, ...) \
	UE_LOG(CategoryName, Verbosity, Format, ##__VA_ARGS__)

// Scoped timing helper for profiling expensive world-simulation work (§19.5).
// Usage:
//   EC_SCOPE_CYCLE_COUNTER(Edit, LogECWorld);
#define EC_SCOPE_CYCLE_COUNTER(CounterName, CategoryName) \
	SCOPE_CYCLE_COUNTER_STAT(STAT_##CounterName); \
	UE_LOG(CategoryName, VeryVerbose, TEXT("Scope: " #CounterName));

// Assertion that logs instead of crashing in shipping where appropriate.
#define EC_ENSURE(Expr) \
	ensureMsgf((Expr), TEXT("EclipseCity ensure failed: %s"), TEXT(#Expr))
