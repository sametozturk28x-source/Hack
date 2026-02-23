#include "LobbyHackAnimHelper.h"

#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "OpponentCardWidget.h"

void ULobbyHackAnimHelper::TypewriterReveal(UTextBlock* Target, const FString& Text, float CharDelay)
{
	if (!Target)
	{
		return;
	}

	Target->SetText(FText::FromString(Text));
	Target->SetMinDesiredWidth(FMath::Max(1.f, Text.Len() * CharDelay));
}

void ULobbyHackAnimHelper::NumberCountUp(UTextBlock* Target, float From, float To, float Duration)
{
	if (!Target)
	{
		return;
	}

	const float Alpha = Duration <= 0.f ? 1.f : 1.f;
	const float Value = FMath::Lerp(From, To, Alpha);
	Target->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), Value)));
}

void ULobbyHackAnimHelper::ArcFillAnimation(UImage* ArcImage, float TargetPercent, float Duration)
{
	if (!ArcImage)
	{
		return;
	}

	ArcImage->SetRenderOpacity(FMath::Clamp(TargetPercent / 100.f, 0.f, 1.f));
}

void ULobbyHackAnimHelper::GlitchShake(UWidget* Target, float Intensity, float Duration)
{
	if (!Target)
	{
		return;
	}

	Target->SetRenderTranslation(FVector2D(FMath::FRandRange(-Intensity, Intensity), FMath::FRandRange(-Intensity, Intensity)));
}

void ULobbyHackAnimHelper::NeonPulse(UWidget* Target, FLinearColor Color, int32 PulseCount)
{
	if (!Target)
	{
		return;
	}

	Target->SetRenderOpacity(FMath::Clamp(static_cast<float>(PulseCount) / 2.f, 0.25f, 1.f));
	Target->SetRenderScale(FVector2D(1.0f + (Color.R * 0.02f), 1.0f + (Color.G * 0.02f)));
}

void ULobbyHackAnimHelper::TypewriterSequenceReveal(const TArray<UTextBlock*>& Fields, const TArray<FString>& Values, float DelayBetweenFields)
{
	const int32 Count = FMath::Min(Fields.Num(), Values.Num());
	for (int32 Index = 0; Index < Count; ++Index)
	{
		TypewriterReveal(Fields[Index], Values[Index], DelayBetweenFields);
	}
}

void ULobbyHackAnimHelper::FlashText(UTextBlock* Target, const FString& Text, FLinearColor Color, float Duration)
{
	if (!Target)
	{
		return;
	}

	Target->SetText(FText::FromString(Text));
	Target->SetColorAndOpacity(Color);
	Target->SetRenderOpacity(Duration > 0.f ? 1.f : 0.f);
}

void ULobbyHackAnimHelper::ScanlineSweep(UOverlay* Panel, float Duration)
{
	if (!Panel)
	{
		return;
	}

	Panel->SetRenderOpacity(Duration > 0.f ? 0.08f : 0.f);
}

void ULobbyHackAnimHelper::CardCrackAnimation(UOpponentCardWidget* Card, FOpponentIntelData Data, float Delay)
{
	if (!Card)
	{
		return;
	}

	Card->SetLockedState();
	if (Delay <= 0.f)
	{
		Card->SetOpponents({Data});
		Card->RevealAllData();
	}
}
