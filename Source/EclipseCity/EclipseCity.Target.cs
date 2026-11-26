// Copyright Eclipse City Project. All Rights Reserved.

using UnrealBuildTool;

/// <summary>
/// Game (packaged / play) target for Eclipse City.
/// Windows PC, single-player, third-person. Shipping-capable.
/// </summary>
public class EclipseCityTarget : TargetRules
{
	public EclipseCityTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;

		// Single-player: no dedicated/client/server networking target needed yet,
		// but keep with-editor-off clean separation.
		ExtraModuleNames.AddRange(new string[] { "EclipseCity" });

		bBuildDeveloperTools = false;
		bUseLoggingInShipping = true;
		bUseChecksInShipping = true;

		// Allow the large-world streaming systems to function.
		bCompileChaos = true;
		bCompileChaosVehicles = true;
	}
}
