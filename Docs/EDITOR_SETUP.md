# WILD FIRE — Project Notes

## Open and run the Unreal project
1. Install Unreal Engine 5.4 with the C++ desktop toolchain.
2. Install the Android Studio/SDK/NDK/JDK versions supported by that exact Unreal release.
3. Open `FreeFireClone.uproject` and allow Unreal to compile the module.
4. Press Play in the editor. The default game mode creates a runtime greybox arena, lighting, a HUD and one bot.
5. Adjust `OfflineBotCount` on the active `BRGameMode` to test larger offline encounters (up to 49 bots).

## Current controls
- WASD: move
- Mouse: aim/look
- Left mouse: fire
- R: reload
- Left Shift: sprint
- Left Ctrl: crouch
- Space: jump
- Android: Unreal virtual joystick movement; touch on the right side of the screen fires.

## Current implemented foundation
- Third-person player camera and movement.
- Hitscan weapon with ammo, reload, damage and health.
- Sprint and crouch.
- Basic AI controller bots that scan for nearby player-character targets, pursue, use line-of-sight checks and fire/reload.
- Runtime greybox arena with floor, perimeter walls, cover blocks and basic lighting.
- Native HUD displaying WILD FIRE identity, health, ammunition and crosshair.
- Configurable offline bot count, up to 49.

## Not yet complete or verified
This source foundation is not a finished game. The repository still needs authored production-quality levels for Lost Island, Dead City, Frost Peak, Dustland, Iron Port and Wild Valley; character/weapon/vehicle art and animation; a complete touch HUD; inventory/loot/zone/match systems; full lobby and progression screens; online matchmaking and dedicated servers; audio; optimisation; and a successful Unreal Android package installed and tested on real devices.

The WILD FIRE logo/icon source is in `Branding/`. The previous generic Java/Gradle Android sample was removed because it was not an Unreal 3D game. Do not use a generic Gradle APK as the game release.

## Android packaging
Package from Unreal's Android toolchain after the Unreal project compiles. GitHub Actions cannot build this project on a standard hosted runner because Unreal Engine is not preinstalled there. A self-hosted runner with a licensed Unreal installation and configured Android SDK/NDK/JDK is required for automated Unreal packaging.
