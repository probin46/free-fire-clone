# WILD FIRE — Development Plan

## Milestone 0 — Project foundation
- Establish WILD FIRE identity and master design.
- Keep Unreal Engine project structure consistent.
- Verify module, target and Android packaging configuration.
- Add a reproducible build and validation checklist.

## Milestone 1 — Offline 1v1 vertical slice
- Third-person player pawn with follow camera.
- Touch-friendly Android controls and desktop development input.
- Compact greybox arena with collision and navigation mesh.
- Weapon firing, reload, hit detection, health, elimination and restart.
- One AI opponent with patrol, detection, pursuit, aiming, firing and basic cover.
- Minimal match HUD and clear win/lose state.
- Compile and test in Unreal Editor before attempting Android packaging.

## Milestone 2 — Combat and content foundation
- Weapon definitions, pickups, ammo and reload behavior.
- Animation, audio, hit feedback and improved combat feel.
- Character and environment art pipeline.
- First polished map vertical slice.

## Milestone 3 — Offline battle royale
- 50-participant simulation (one human and up to 49 bots).
- Spawn/deployment, loot, inventory, healing and safe zone.
- Bot-vs-bot combat and survival behaviors.
- Difficulty presets: Easy, Normal, Hard, Expert.
- Performance and memory profiling at target player counts.

## Milestone 4 — Online multiplayer
- 1v1 and 50-player matchmaking.
- Dedicated authoritative servers; clients must not decide trusted combat outcomes.
- Bot backfill for unfilled slots, with clear separation between real players and bots.
- Reconnect handling, match results and basic anti-cheat validation.
- Team modes and private rooms.

## Milestone 5 — Full game
- Six planned maps: Lost Island, Dead City, Frost Peak, Dustland, Iron Port and Wild Valley.
- Characters, cosmetics, vehicles, progression, missions, ranks and events.
- Full audio, animation, accessibility and polished UI.
- Android optimization, device compatibility and release signing.

## Architecture direction
Use Unreal Engine 5 with C++ for core gameplay and networking authority, and Blueprint for iteration. Keep gameplay systems modular: Player, Combat, Weapon, Inventory, AI, Match, Zone, Vehicle, UI and Online services.

## Build prerequisites and release gate
A compatible Unreal Engine installation and Android toolchain are required to produce a real Android package. GitHub Actions can automate builds only when a properly licensed and provisioned Unreal build environment is available. A generic Gradle workflow does not build this Unreal project.

Do not mark a milestone complete until it compiles, runs and is tested. Do not describe an APK as working until the actual Unreal Android package is built and installed/tested on a device.
