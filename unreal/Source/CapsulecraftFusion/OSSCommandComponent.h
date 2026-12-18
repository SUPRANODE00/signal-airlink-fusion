#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OSSCommandComponent.generated.h"

/**
 * OSS Operable Synthesis Server command model (AIRLINK v2.9.0 mirror).
 * Deterministic templates only; never executes untrusted input.
 * SIMULATED: no RF/OTA emission, external_actions_enabled=false.
 */
UCLASS(ClassGroup = (Capsulecraft), meta = (BlueprintSpawnableComponent))
class CAPSULECRAFTFUSION_API UOSSCommandComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOSSCommandComponent();

	UFUNCTION(BlueprintCallable, Category = "Capsulecraft|OSS")
	FString RunOSSCommand(const FString& Command) const;

	UFUNCTION(BlueprintCallable, Category = "Capsulecraft|OSS")
	TArray<FString> ReservationTiers() const;
};
