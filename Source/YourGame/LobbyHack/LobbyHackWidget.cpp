#include "LobbyHackWidget.h"

#include "Components/TextBlock.h"
#include "OpponentCardWidget.h"

void ULobbyHackWidget::SetPayload(const FLobbyHackPayload& InPayload)
{
	Payload = InPayload;

	if (OpponentCardWidget)
	{
		OpponentCardWidget->SetOpponents(Payload.Opponents);
	}
}

void ULobbyHackWidget::PlayEntryAnimation()
{
	if (TopStatusText)
	{
		TopStatusText->SetText(FText::FromString(TEXT("ACCESSING MATCH DATABASE...")));
	}

	if (BottomStatusText)
	{
		BottomStatusText->SetText(FText::FromString(TEXT("● LOBBY INTEL ACTIVE")));
	}
}

void ULobbyHackWidget::PlayExitGlitchAnimation(bool bAccepted)
{
	if (TopStatusText)
	{
		TopStatusText->SetText(FText::FromString(bAccepted ? TEXT("SESSION CONFIRMED") : TEXT("SESSION ABORTED")));
	}
}

void ULobbyHackWidget::EnterLockedState()
{
	if (OpponentCardWidget)
	{
		OpponentCardWidget->SetLockedState();
	}
}

void ULobbyHackWidget::RevealAllImmediately()
{
	if (OpponentCardWidget)
	{
		OpponentCardWidget->RevealAllData();
	}
}

void ULobbyHackWidget::HandleRevealPhase(int32 PhaseIndex, FLinearColor TeamColor)
{
	if (!OpponentCardWidget)
	{
		return;
	}

	if (PhaseIndex == 10)
	{
		OpponentCardWidget->OnIntelAcquired(TeamColor);
		if (TopStatusText)
		{
			TopStatusText->SetText(FText::FromString(TEXT("INTEL ACQUIRED")));
		}
	}
	else
	{
		OpponentCardWidget->ApplyRevealPhase(PhaseIndex);
	}
}
