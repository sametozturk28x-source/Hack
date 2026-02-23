#pragma once

#include "CoreMinimal.h"
#include "LobbyHackDataTypes.h"

/** Generates local test payloads for immediate UI preview without backend integration. */
class YOURGAME_API FLobbyHackMockData
{
public:
	static FLobbyHackPayload GeneratePayload();
};
