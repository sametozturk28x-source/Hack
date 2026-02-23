#pragma once

#include "CoreMinimal.h"
#include "LobbyHackDataTypes.generated.h"

/** Matchmaking queue type used by lobby intel overlay. */
UENUM(BlueprintType)
enum class EQueueType : uint8
{
	Solo UMETA(DisplayName = "Solo"),
	Duo UMETA(DisplayName = "Duo"),
	Unknown UMETA(DisplayName = "Unknown")
};

/** Server region enum mirroring common MLBB-like region groupings. */
UENUM(BlueprintType)
enum class EServerRegion : uint8
{
	SEA UMETA(DisplayName = "SEA"),
	NA UMETA(DisplayName = "NA"),
	EU UMETA(DisplayName = "EU"),
	SA UMETA(DisplayName = "SA"),
	ME UMETA(DisplayName = "ME"),
	TR UMETA(DisplayName = "TR"),
	Unknown UMETA(DisplayName = "Unknown")
};

/** Rank tier buckets displayed by the intel card. */
UENUM(BlueprintType)
enum class ERankTier : uint8
{
	Warrior UMETA(DisplayName = "Warrior"),
	Elite UMETA(DisplayName = "Elite"),
	Master UMETA(DisplayName = "Master"),
	Grandmaster UMETA(DisplayName = "Grandmaster"),
	Epic UMETA(DisplayName = "Epic"),
	Legend UMETA(DisplayName = "Legend"),
	Mythic UMETA(DisplayName = "Mythic"),
	MythicalGlory UMETA(DisplayName = "Mythical Glory"),
	MythicalImmortal UMETA(DisplayName = "Mythical Immortal"),
	Unknown UMETA(DisplayName = "Unknown")
};

/** Per-opponent data packet consumed by the UI reveal flow. */
USTRUCT(BlueprintType)
struct FOpponentIntelData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	FString Nickname = TEXT("Unknown");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	FString InGameID = TEXT("Unknown (#000000)");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	EServerRegion Server = EServerRegion::Unknown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	float WinRate = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	int32 TotalGames = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	int32 WinCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	int32 LossCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	ERankTier CurrentRank = ERankTier::Unknown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	int32 CurrentStars = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	int32 MythicPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	ERankTier PeakRank = ERankTier::Unknown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	EQueueType QueueType = EQueueType::Unknown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	FString DuoPartnerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	bool bDataLoaded = false;
};

/** Match-found payload passed into the subsystem. */
USTRUCT(BlueprintType)
struct FLobbyHackPayload
{
	GENERATED_BODY()

	/** Keeping this array allows 5v5 overlays while preserving first element compatibility. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	TArray<FOpponentIntelData> Opponents;

	/** Optional single-opponent compatibility field requested in design notes. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	FOpponentIntelData OpponentData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	FString LocalPlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LobbyHack")
	float AcceptTimer = 30.f;
};
