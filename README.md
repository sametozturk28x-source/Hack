# Lobby Hack Overlay (Stylized Match Intel UI)

> This module is a **UI presentation layer** for already-available matchmaking data. It does not perform memory injection, packet interception, or unauthorized access.

## Files generated
- `Source/YourGame/LobbyHack/*` for subsystem, data types, widgets, animation helpers, and mock payload.
- `Content/UI/LobbyHack/*.uasset` placeholders for UMG blueprints.
- `Content/Materials/LobbyHack/*.uasset` placeholders for material assets.
- `Content/Textures/LobbyHack/*` placeholders for texture assets and folders.

## Integration steps
1. Register your module build dependencies with UMG and Slate.
2. Create blueprint child widgets:
   - `WBP_LobbyHack` from `ULobbyHackWidget`
   - `WBP_OpponentCard` from `UOpponentCardWidget`
3. Assign `LobbyHackWidgetClass` on `ULobbyHackSubsystem` (Project Settings or bootstrap code).
4. Call:

```cpp
ULobbyHackSubsystem* LobbyHack = GetGameInstance()->GetSubsystem<ULobbyHackSubsystem>();
FLobbyHackPayload Payload = FLobbyHackMockData::GeneratePayload();
LobbyHack->OnMatchFound(Payload);
```

5. On accept screen close:

```cpp
LobbyHack->OnAcceptScreenClosed(bWasAccepted);
```

## Mobile requirements notes
- Use a `SafeZone` root in `WBP_LobbyHack`.
- Set overlay root visibility to `Self Hit Test Invisible` to allow accept/decline taps.
- Minimum font sizing targets: body 24, nickname 36, percentage 48.
- Add portrait + landscape size box variants via `WidgetSwitcher`.
- Enable reduced motion by binding subsystem `bReduceMotion` from user settings.
- Enable low quality mode by binding subsystem `bLowQualityMode` for static fallback visuals.

## Test blueprint
- Placeholder included: `Content/UI/LobbyHack/BP_LobbyHackTest.uasset`.
- In editor, create an actor/widget tester that calls `FLobbyHackMockData::GeneratePayload()` and then `OnMatchFound`.
