// Copyright Eclipse City Project. All Rights Reserved.

using UnrealBuildTool;

public class EclipseCity : ModuleRules
{
	public EclipseCity(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;

		// ------------------------------------------------------------------
		// Public dependencies: modules whose types appear in our public headers.
		// Only list modules we are confident exist in UE 5.4+.
		// ------------------------------------------------------------------
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"ChaosVehicles",
			"Chaos",
			"PhysicsCore",
			"MassEntity",
			"MassGameplay",
			"StateTree",
			"SmartObjects",
			"AIModule",
			"GameplayTasks",
			"NavigationSystem",
			"Niagara",
			"Metasound",
			"UMG",
			"Slate",
			"SlateCore",
			"PCG",
			"GeometryCollectionEngine",
			"ChaosSolverEngine",
			"DataLayer",
			"WorldPartition",
			"GameplayTags",
			"DeveloperSettings"
		});

		// ------------------------------------------------------------------
		// Private dependencies: implementation-only modules.
		// ------------------------------------------------------------------
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"RenderCore",
			"NetCore"
		});

		// ------------------------------------------------------------------
		// Optimization: disable unity build only while iterating on a single TU
		// if needed; left enabled for normal builds.
		// ------------------------------------------------------------------
		bUseUnity = true;
	}
}
