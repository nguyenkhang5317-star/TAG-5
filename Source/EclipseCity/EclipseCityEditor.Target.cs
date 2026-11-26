// Copyright Eclipse City Project. All Rights Reserved.

using UnrealBuildTool;

/// <summary>
/// Editor target for Eclipse City (compiles the EclipseCity module for the editor
/// so Blueprints, Data Assets and Maps can reference the C++ types).
/// </summary>
public class EclipseCityEditorTarget : TargetRules
{
	public EclipseCityEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;

		ExtraModuleNames.AddRange(new string[] { "EclipseCity" });

		bBuildDeveloperTools = true;
	}
}
