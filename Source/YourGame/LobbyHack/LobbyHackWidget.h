#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyHackDataTypes.h"
#include "LobbyHackWidget.generated.h"

class UOpponentCardWidget;
class UTextBlock;

/** Root overlay widget for lobby intel panel. */
UCLASS(BlueprintType)
class YOURGAME_API ULobbyHackWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SetPayload(const FLobbyHackPayload& InPayload);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SetReduceMotion(bool bInReduceMotion) { bReduceMotion = bInReduceMotion; }

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SetLowQualityMode(bool bInLowQuality) { bLowQualityMode = bInLowQuality; }

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void PlayEntryAnimation();

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void PlayExitGlitchAnimation(bool bAccepted);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void EnterLockedState();

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void RevealAllImmediately();

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void HandleRevealPhase(int32 PhaseIndex, FLinearColor TeamColor);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Timing")
	float FakeLoadDuration = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Style")
	FLinearColor OverlayTint = FLinearColor(0.f, 0.f, 0.f, 0.6f);

	UPROPERTY(meta = (BindWidgetOptional))
	UOpponentCardWidget* OpponentCardWidget;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* TopStatusText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* BottomStatusText;

private:
	UPROPERTY()
	FLobbyHackPayload Payload;

	bool bReduceMotion = false;
	bool bLowQualityMode = false;
};
