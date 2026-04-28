using UnrealBuildTool;
using System.Collections.Generic;

public class AfterSingularityTarget : TargetRules
{
	public AfterSingularityTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AfterSingularity");
	}
}
