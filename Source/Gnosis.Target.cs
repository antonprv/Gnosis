// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

using UnrealBuildTool;
using System.Collections.Generic;

public class GnosisTarget : TargetRules
{
	public GnosisTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V4;

		ExtraModuleNames.AddRange( new string[] { "Gnosis" } );
	}
}
