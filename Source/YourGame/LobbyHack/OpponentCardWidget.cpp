#include "OpponentCardWidget.h"

#include "Components/TextBlock.h"

void UOpponentCardWidget::SetOpponents(const TArray<FOpponentIntelData>& InOpponents)
{
	Opponents = InOpponents;
}

void UOpponentCardWidget::SetLockedState()
{
	if (NicknameText)
	{
		NicknameText->SetText(FText::FromString(TEXT("SCANNING OPPONENT...")));
	}
	if (IDText)
	{
		IDText->SetText(FText::FromString(TEXT("ENCRYPTING...")));
	}
}

void UOpponentCardWidget::ApplyRevealPhase(int32 PhaseIndex)
{
	if (Opponents.Num() == 0)
	{
		return;
	}

	const FOpponentIntelData& First = Opponents[0];

	switch (PhaseIndex)
	{
	case 2:
		if (NicknameText) NicknameText->SetText(FText::FromString(First.Nickname));
		break;
	case 3:
		if (IDText) IDText->SetText(FText::FromString(First.InGameID));
		break;
	case 4:
		if (WinRateText) WinRateText->SetText(FText::FromString(FString::Printf(TEXT("%.1f%% %s"), First.WinRate, *ResolveThreatLabel(First.WinRate))));
		break;
	case 6:
		if (RankText) RankText->SetText(FText::FromString(UEnum::GetDisplayValueAsText(First.CurrentRank).ToString()));
		break;
	case 8:
		if (QueueText) QueueText->SetText(FText::FromString(UEnum::GetDisplayValueAsText(First.QueueType).ToString()));
		break;
	default:
		break;
	}
}

void UOpponentCardWidget::RevealAllData()
{
	for (int32 Phase = 1; Phase <= 10; ++Phase)
	{
		ApplyRevealPhase(Phase);
	}
}

void UOpponentCardWidget::OnIntelAcquired(const FLinearColor& TeamColor)
{
	if (QueueText)
	{
		QueueText->SetColorAndOpacity(TeamColor);
	}
}

FLinearColor UOpponentCardWidget::ResolveWinRateColor(float WinRate) const
{
	if (WinRate < 45.f) return FLinearColor(1.f, 0.267f, 0.267f, 1.f);
	if (WinRate <= 51.f) return FLinearColor(0.666f, 0.666f, 0.666f, 1.f);
	if (WinRate <= 58.f) return FLinearColor(1.f, 0.843f, 0.f, 1.f);
	if (WinRate <= 65.f) return FLinearColor(1.f, 0.533f, 0.f, 1.f);
	return FLinearColor(0.8f, 0.267f, 1.f, 1.f);
}

FString UOpponentCardWidget::ResolveThreatLabel(float WinRate) const
{
	if (WinRate < 45.f) return TEXT("EASY TARGET");
	if (WinRate <= 51.f) return TEXT("AVERAGE");
	if (WinRate <= 58.f) return TEXT("SOLID PLAYER");
	if (WinRate <= 65.f) return TEXT("SMURF ALERT");
	return TEXT("DANGER");
}
