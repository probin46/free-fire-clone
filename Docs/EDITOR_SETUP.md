# Unreal Editor Setup

The repository contains the first C++ gameplay scaffold. It is not yet a packaged game: Unreal-generated map, mesh, animation, UI, audio, and environment assets still need to be authored in Unreal Editor.

## Open the project
1. Install Unreal Engine 5.4 and the Android build toolchain (Android Studio/SDK/NDK versions supported by that UE release).
2. Clone this repository and open `FreeFireClone.uproject`.
3. Allow Unreal to generate project files and compile the `FreeFireClone` C++ module.

## Create the first test arena
1. Create a new level named `Content/Maps/Arena`.
2. Add a large floor mesh and several wall/cover meshes with collision enabled.
3. Add a `PlayerStart` above the floor.
4. Add a `NavMeshBoundsVolume` covering the walkable arena. Press P to visualize the navigation mesh and ensure the floor is green.
5. In World Settings, set GameMode Override to `BRGameMode` (or use the configured default game mode).
6. Set the arena as the Editor Startup Map and Game Default Map in Project Settings > Maps & Modes.
7. Press Play. The game mode spawns one bot by default. Set `OfflineBotCount` on the game mode to test more bots.

## Current prototype controls
- WASD: move
- Mouse: look
- Space: jump
- Left mouse: fire
- R: reload
- Touch currently triggers fire only; a complete mobile HUD with separate movement, camera, aim, fire and reload controls remains to be implemented.

## Known prototype limitations
- The bot uses basic navigation pursuit and close-range damage, not production shooting, cover selection, looting, healing, or zone behavior.
- No finished art, character rigs, weapon meshes, animations, sound, UI, inventory, vehicles, parachute, safe zone, matchmaking, or dedicated-server code is included yet.
- Online play and 50-player replication are later milestones; this scaffold is offline-only.
- A successful Android APK has not been built or tested. Unreal Engine plus a configured Android toolchain are required.
