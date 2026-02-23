#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LobbyHackDataTypes.h"
#include "LobbyHackSubsystem.generated.h"

class ULobbyHackWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHackPhaseComplete, int32, PhaseIndex);

/**
 * Game-instance subsystem that owns the match accept intel overlay lifecycle.
 * This implementation consumes already-available matchmaking payload data only.
 */
UCLASS(BlueprintType)
class YOURGAME_API ULobbyHackSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Called the instant match accept screen opens. */
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void OnMatchFound(const FLobbyHackPayload& Payload);

	/** Spawns the overlay and starts entry sequence. */
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SpawnLobbyHackWidget();

	/** Executes phase-based opponent reveal flow. */
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void StartOpponentRevealSequence();

	/** Handles cleanup when accept screen closes. */
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void OnAcceptScreenClosed(bool bAccepted);

	UPROPERTY(BlueprintAssignable, Category = "LobbyHack")
	FOnHackPhaseComplete OnHackPhaseComplete;

	/** Tunables */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Timing")
	float RevealPhaseInterval = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Timing")
	float BootSequenceDuration = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Options")
	bool bReduceMotion = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Options")
	bool bLowQualityMode = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Style")
	FLinearColor TeamRevealColor = FLinearColor(1.f, 0.2f, 0.2f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Class")
	TSubclassOf<ULobbyHackWidget> LobbyHackWidgetClass;

	UFUNCTION(BlueprintPure, Category = "LobbyHack")
	const FLobbyHackPayload& GetCachedPayload() const { return CachedPayload; }

private:
	UFUNCTION()
	void HandleBootComplete();

	UFUNCTION()
	void AdvanceRevealPhase();

	void PushPayloadToWidget();

	UPROPERTY()
	ULobbyHackWidget* ActiveWidget = nullptr;

	UPROPERTY()
	FLobbyHackPayload CachedPayload;

	FTimerHandle BootTimerHandle;
	FTimerHandle RevealTimerHandle;
	int32 CurrentPhase = 0;
};
