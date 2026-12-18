#include "OSSCommandComponent.h"

UOSSCommandComponent::UOSSCommandComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

TArray<FString> UOSSCommandComponent::ReservationTiers() const
{
	return { TEXT("tier-1-intrinsic"), TEXT("tier-2-dielectric"),
		TEXT("tier-3-iot"), TEXT("tier-4-telemetry"),
		TEXT("tier-5-zenith") };
}

FString UOSSCommandComponent::RunOSSCommand(const FString& Command) const
{
	const FString Cmd = Command.TrimStartAndEnd().ToLower();
	if (Cmd == TEXT("oss status"))
	{
		return TEXT("OSS Operable Synthesis Server - 7 tasks, 4 jobs, "
			"5 reservation tiers - REG-AGENT-01 - SIMULATED");
	}
	if (Cmd == TEXT("oss emit zenith"))
	{
		return TEXT("SIMULATED zenith-axis emission model from ZENITH-01. "
			"RF emitted: false. OTA: simulated only.");
	}
	if (Cmd == TEXT("oss radar antipode"))
	{
		return TEXT("SIMULATED antipodal-radar receptive-sensor sweep.");
	}
	if (Cmd.StartsWith(TEXT("oss reserve ")))
	{
		const FString Tier = Cmd.Mid(12).TrimStartAndEnd();
		if (ReservationTiers().Contains(Tier))
		{
			return FString::Printf(
				TEXT("Reserved %s on egress/ingress node-spine (simulated)."),
				*Tier);
		}
		return TEXT("Unknown tier.");
	}
	if (Cmd == TEXT("oss spine align b2b"))
	{
		return TEXT("B2B spine-complex aligned (simulated): subzero-backplane "
			"-> Trinity-declination -> inverted cruX -> B2B spine -> Atlantis.");
	}
	if (Cmd == TEXT("oss atlantis surface"))
	{
		return TEXT("Atlantis surfacing from wetware/waterfield complex "
			"(symbolic model), 98.6 F node-lock anchored. SIMULATED.");
	}
	return TEXT("Unknown command. Commands: oss status, oss emit zenith, "
		"oss radar antipode, oss reserve <tier>, oss spine align b2b, "
		"oss atlantis surface");
}
