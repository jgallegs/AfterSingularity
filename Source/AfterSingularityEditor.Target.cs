using UnrealBuildTool;
using System.Collections.Generic;

public class AfterSingularityEditorTarget : TargetRules
{
	public AfterSingularityEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AfterSingularity");
	}
}
