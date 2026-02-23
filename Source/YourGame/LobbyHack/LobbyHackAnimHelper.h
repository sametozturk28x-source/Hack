#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LobbyHackDataTypes.h"
#include "LobbyHackAnimHelper.generated.h"

class UTextBlock;
class UImage;
class UWidget;
class UOverlay;
class UOpponentCardWidget;

/** Utility animation helpers callable from C++ and Blueprints. */
UCLASS()
class YOURGAME_API ULobbyHackAnimHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void TypewriterReveal(UTextBlock* Target, const FString& Text, float CharDelay = 0.04f);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void NumberCountUp(UTextBlock* Target, float From, float To, float Duration);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void ArcFillAnimation(UImage* ArcImage, float TargetPercent, float Duration);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void GlitchShake(UWidget* Target, float Intensity, float Duration);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void NeonPulse(UWidget* Target, FLinearColor Color, int32 PulseCount);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void TypewriterSequenceReveal(const TArray<UTextBlock*>& Fields, const TArray<FString>& Values, float DelayBetweenFields);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void FlashText(UTextBlock* Target, const FString& Text, FLinearColor Color, float Duration);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void ScanlineSweep(UOverlay* Panel, float Duration);

	UFUNCTION(BlueprintCallable, Category = "LobbyHack|Animation")
	static void CardCrackAnimation(UOpponentCardWidget* Card, FOpponentIntelData Data, float Delay);
};
