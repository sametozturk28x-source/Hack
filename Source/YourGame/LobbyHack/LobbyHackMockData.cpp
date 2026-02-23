#include "LobbyHackMockData.h"

FLobbyHackPayload FLobbyHackMockData::GeneratePayload()
{
	FLobbyHackPayload Payload;
	Payload.LocalPlayerID = TEXT("LocalHero_9081");
	Payload.AcceptTimer = 30.f;

	const TArray<FString> Names = {
		TEXT("DarkBlade99"),
		TEXT("KuzgunTR"),
		TEXT("SilentNova"),
		TEXT("HexRunner"),
		TEXT("MythSh4dow")
	};

	for (int32 Index = 0; Index < 5; ++Index)
	{
		FOpponentIntelData Data;
		Data.Nickname = Names[Index];
		Data.InGameID = FString::Printf(TEXT("%s (#%06d)"), *Names[Index], 100000 + (Index * 73));
		Data.Server = (Index == 1) ? EServerRegion::TR : EServerRegion::SEA;
		Data.WinRate = 49.f + Index * 3.7f;
		Data.TotalGames = 400 + Index * 120;
		Data.WinCount = FMath::RoundToInt(Data.TotalGames * (Data.WinRate / 100.f));
		Data.LossCount = Data.TotalGames - Data.WinCount;
		Data.CurrentRank = Index >= 3 ? ERankTier::Mythic : ERankTier::Legend;
		Data.CurrentStars = 3 + Index;
		Data.MythicPoints = 420 + Index * 88;
		Data.PeakRank = Index == 4 ? ERankTier::MythicalGlory : Data.CurrentRank;
		Data.QueueType = Index % 2 == 0 ? EQueueType::Solo : EQueueType::Duo;
		Data.DuoPartnerID = Data.QueueType == EQueueType::Duo ? FString::Printf(TEXT("Partner_%d"), Index) : TEXT("");
		Data.bDataLoaded = true;
		Payload.Opponents.Add(Data);
	}

	Payload.OpponentData = Payload.Opponents[0];
	return Payload;
}
