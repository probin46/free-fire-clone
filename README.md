# WILD FIRE

WILD FIRE is an original Android-first third-person action shooter. It is not a Free Fire reskin or a 2D top-down game.

## Project identity
- **Title:** WILD FIRE
- **Engine:** Unreal Engine 5.4
- **Runtime:** C++ gameplay systems with Unreal content/Blueprint support
- **Target:** Android first, with scalable quality settings
- **Visual direction:** cinematic modern action, charcoal/steel surfaces, ember orange and restrained red

## Game scope
The intended full game includes offline solo and bot matches, a 50-player survival mode, PvE missions, online 1v1 and 50-player matches, squads, six original environments, weapons, vehicles, character customisation, progression, and a complete mobile interface.

The six planned environments are Lost Island, Dead City, Frost Peak, Dustland, Iron Port, and Wild Valley. These are original WILD FIRE locations.

## Repository status
The repository contains the Unreal Engine C++ foundation and game design documentation. The previous Java/Gradle top-down sample has been removed because it was not the requested 3D game and could produce a misleading placeholder APK.

**There is not yet a verified playable Unreal Android APK in this repository.** Packaging the actual game requires Unreal Engine 5.4 with its Android build toolchain (Android SDK, NDK, and JDK) and real game content. A generic Gradle build is not an Unreal game build.

## Open the project
1. Open `FreeFireClone.uproject` in Unreal Engine 5.4.
2. Allow Unreal to compile the C++ module.
3. Configure the Android SDK/NDK/JDK versions supported by that Unreal installation.
4. Package the Android build from Unreal's Project Launcher or RunUAT.

The technical module retains its original internal name, `FreeFireClone`, to avoid breaking existing C++ references. The shipped game identity is WILD FIRE.
