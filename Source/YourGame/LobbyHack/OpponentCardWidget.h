#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyHackDataTypes.h"
#include "OpponentCardWidget.generated.h"

class UTextBlock;

/** Card widget that presents one or more opponents in a staged reveal flow. */
UCLASS(BlueprintType)
class YOURGAME_API UOpponentCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SetOpponents(const TArray<FOpponentIntelData>& InOpponents);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void SetLockedState();

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void ApplyRevealPhase(int32 PhaseIndex);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void RevealAllData();

	UFUNCTION(BlueprintCallable, Category = "LobbyHack")
	void OnIntelAcquired(const FLinearColor& TeamColor);

	UFUNCTION(BlueprintPure, Category = "LobbyHack")
	FLinearColor ResolveWinRateColor(float WinRate) const;

	UFUNCTION(BlueprintPure, Category = "LobbyHack")
	FString ResolveThreatLabel(float WinRate) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Style")
	FLinearColor LockedBorderColor = FLinearColor(1.f, 0.2f, 0.2f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack|Style")
	FLinearColor RevealedBorderColor = FLinearColor(0.1f, 1.f, 0.4f, 1.f);

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* NicknameText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* IDText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* WinRateText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* RankText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* QueueText;

private:
	UPROPERTY()
	TArray<FOpponentIntelData> Opponents;
};
