#include "ZenithAxisActor.h"
#include "DrawDebugHelpers.h"

AZenithAxisActor::AZenithAxisActor()
{
	PrimaryActorTick.bCanEverTick = true;
	SensorPositions = {
		FVector(0.0f, 0.0f, 1.778f),   // SENSOR-ZENITH
		FVector(1.0f, 0.0f, 0.889f),   // SENSOR-SOLAR
		FVector(0.4f, 0.4f, 0.889f),   // SENSOR-CAPSULE
		FVector(-0.8f, 0.3f, 0.5f),    // SENSOR-DIELECTRIC
		FVector(0.2f, -0.9f, 1.2f),    // SENSOR-RADIOGRAPH (simulated)
		FVector(-0.5f, -0.5f, 0.2f),   // SENSOR-TELEMETRY
	};
}

void AZenithAxisActor::InitiateRadiusSweep()
{
	bSweepActive = !bSweepActive;
}

void AZenithAxisActor::AutoSynchronizeGrid()
{
	SweepAngleDeg = 0.0f;
	UE_LOG(LogTemp, Log,
		TEXT("REG-AGENT-01 auto-synchronized solar/zenith grid (SIMULATED)"));
}

TArray<FString> AZenithAxisActor::SweepHits() const
{
	static const TCHAR* Names[] = {
		TEXT("SENSOR-ZENITH"), TEXT("SENSOR-SOLAR"), TEXT("SENSOR-CAPSULE"),
		TEXT("SENSOR-DIELECTRIC"), TEXT("SENSOR-RADIOGRAPH"),
		TEXT("SENSOR-TELEMETRY"),
	};
	struct FHit { FString Name; float Dist; float Bearing; };
	TArray<FHit> Hits;
	for (int32 i = 0; i < SensorPositions.Num() && i < 6; ++i)
	{
		const FVector P = SensorPositions[i];
		const float Dist = FMath::Sqrt(P.X * P.X + P.Y * P.Y);
		float Bearing = FMath::RadiansToDegrees(FMath::Atan2(P.Y, P.X));
		if (Bearing < 0.0f) { Bearing += 360.0f; }
		float Delta = FMath::Abs(FMath::Fmod(Bearing - SweepAngleDeg + 180.0f, 360.0f) - 180.0f);
		if (Dist <= 2.0f && (Dist < 0.05f || Delta <= 12.0f))
		{
			Hits.Add({ Names[i], Dist, Bearing });
		}
	}
	Hits.Sort([](const FHit& A, const FHit& B) { return A.Dist < B.Dist; });
	TArray<FString> Out;
	for (int32 i = 0; i < Hits.Num(); ++i)
	{
		bool bShadowed = false;
		for (int32 j = 0; j < i; ++j)
		{
			if (FMath::Abs(Hits[j].Bearing - Hits[i].Bearing) <= 6.0f)
			{
				bShadowed = true;
			}
		}
		Out.Add(Hits[i].Name + (bShadowed ? TEXT(" [SHADOWED]") : TEXT("")));
	}
	return Out;
}

void AZenithAxisActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bSweepActive)
	{
		SweepAngleDeg = FMath::Fmod(SweepAngleDeg + DeltaSeconds * 30.0f, 360.0f);
	}
	const FVector Origin = GetActorLocation();
	const float Cm = 100.0f; // Unreal units are centimetres.
	// Zenith axis +Z.
	DrawDebugLine(GetWorld(), Origin,
		Origin + FVector(0, 0, ZenithHeightM * Cm), FColor::Yellow, false, -1.0f, 0, 3.0f);
	// Cube wireframe (2 m footprint, zenith height).
	const float H = ZenithHeightM * Cm;
	const FVector C[8] = {
		{-Cm,-Cm,0},{Cm,-Cm,0},{Cm,Cm,0},{-Cm,Cm,0},
		{-Cm,-Cm,H},{Cm,-Cm,H},{Cm,Cm,H},{-Cm,Cm,H},
	};
	const int32 E[12][2] = {{0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7}};
	for (const auto& Edge : E)
	{
		DrawDebugLine(GetWorld(), Origin + C[Edge[0]], Origin + C[Edge[1]],
			FColor::Orange, false, -1.0f, 0, 1.0f);
	}
	// Radius-sweep beam + receptive sensors.
	const float Rad = FMath::DegreesToRadians(SweepAngleDeg);
	DrawDebugLine(GetWorld(), Origin + FVector(0, 0, H * 0.5f),
		Origin + FVector(FMath::Cos(Rad) * 1.6f * Cm,
			FMath::Sin(Rad) * 1.6f * Cm, H * 0.5f),
		FColor::Red, false, -1.0f, 0, 2.0f);
	for (const FVector& P : SensorPositions)
	{
		DrawDebugSphere(GetWorld(), Origin + P * Cm, 6.0f, 12, FColor::Green);
	}
}
