#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZenithAxisActor.generated.h"

/**
 * Zenith-axis cube with solar/zenith grid, radius sweep and
 * receptive-sensor shadowing. SIMULATED visualization only:
 * no RF/OTA emission, external_actions_enabled=false.
 * Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. Registry-agent REG-AGENT-01.
 */
UCLASS()
class CAPSULECRAFTFUSION_API AZenithAxisActor : public AActor
{
	GENERATED_BODY()

public:
	AZenithAxisActor();

	/** Standing zenith-axis (+Z) height in metres. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Capsulecraft")
	float ZenithHeightM = 1.778f;

	/** Thermal node-lock reference (Fahrenheit). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Capsulecraft")
	float NodeLockF = 98.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Capsulecraft")
	float SweepAngleDeg = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Capsulecraft")
	bool bSweepActive = false;

	/** Receptive sensor positions in cube space (metres). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Capsulecraft")
	TArray<FVector> SensorPositions;

	UFUNCTION(BlueprintCallable, Category = "Capsulecraft")
	void InitiateRadiusSweep();

	UFUNCTION(BlueprintCallable, Category = "Capsulecraft")
	void AutoSynchronizeGrid();

	/** Names of sensors in the current beam; shadowed ones suffixed. */
	UFUNCTION(BlueprintCallable, Category = "Capsulecraft")
	TArray<FString> SweepHits() const;

	virtual void Tick(float DeltaSeconds) override;
};
