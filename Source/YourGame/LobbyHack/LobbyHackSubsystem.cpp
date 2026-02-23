#include "LobbyHackSubsystem.h"

#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "LobbyHackWidget.h"

void ULobbyHackSubsystem::OnMatchFound(const FLobbyHackPayload& Payload)
{
	CachedPayload = Payload;

	if (CachedPayload.Opponents.Num() == 0)
	{
		CachedPayload.Opponents.Add(CachedPayload.OpponentData);
	}

	SpawnLobbyHackWidget();

	if (!GetWorld())
	{
		return;
	}

	if (bReduceMotion)
	{
		StartOpponentRevealSequence();
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(BootTimerHandle, this, &ULobbyHackSubsystem::HandleBootComplete, BootSequenceDuration, false);
}

void ULobbyHackSubsystem::SpawnLobbyHackWidget()
{
	if (!LobbyHackWidgetClass || !GetWorld())
	{
		return;
	}

	if (ActiveWidget)
	{
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
	{
		return;
	}

	ActiveWidget = CreateWidget<ULobbyHackWidget>(PC, LobbyHackWidgetClass);
	if (!ActiveWidget)
	{
		return;
	}

	ActiveWidget->bIsFocusable = false;
	ActiveWidget->SetPayload(CachedPayload);
	ActiveWidget->SetReduceMotion(bReduceMotion);
	ActiveWidget->SetLowQualityMode(bLowQualityMode);
	ActiveWidget->AddToViewport(200);
	ActiveWidget->PlayEntryAnimation();

	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(true);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PC->SetInputMode(InputMode);
}

void ULobbyHackSubsystem::StartOpponentRevealSequence()
{
	CurrentPhase = 0;

	if (ActiveWidget)
	{
		PushPayloadToWidget();
		ActiveWidget->EnterLockedState();
	}

	if (!GetWorld())
	{
		return;
	}

	if (bReduceMotion)
	{
		for (int32 Index = 1; Index <= 10; ++Index)
		{
			CurrentPhase = Index;
			OnHackPhaseComplete.Broadcast(CurrentPhase);
		}
		if (ActiveWidget)
		{
			ActiveWidget->RevealAllImmediately();
		}
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(RevealTimerHandle, this, &ULobbyHackSubsystem::AdvanceRevealPhase, RevealPhaseInterval, true);
}

void ULobbyHackSubsystem::OnAcceptScreenClosed(bool bAccepted)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(BootTimerHandle);
		GetWorld()->GetTimerManager().ClearTimer(RevealTimerHandle);
	}

	if (ActiveWidget)
	{
		ActiveWidget->PlayExitGlitchAnimation(bAccepted);
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}
}

void ULobbyHackSubsystem::HandleBootComplete()
{
	StartOpponentRevealSequence();
}

void ULobbyHackSubsystem::AdvanceRevealPhase()
{
	++CurrentPhase;
	OnHackPhaseComplete.Broadcast(CurrentPhase);

	if (ActiveWidget)
	{
		ActiveWidget->HandleRevealPhase(CurrentPhase, TeamRevealColor);
	}

	if (CurrentPhase >= 10 && GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(RevealTimerHandle);
	}
}

void ULobbyHackSubsystem::PushPayloadToWidget()
{
	if (!ActiveWidget)
	{
		return;
	}

	ActiveWidget->SetPayload(CachedPayload);
}
