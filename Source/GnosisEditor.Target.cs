// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

using UnrealBuildTool;
using System.Collections.Generic;

public class GnosisEditorTarget : TargetRules
{
	public GnosisEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V4;

		ExtraModuleNames.AddRange( new string[] { "Gnosis" } );
	}
}
