# Development Plan

## Milestone 1 — Offline 1v1 prototype
- Third-person player pawn with camera and touch-friendly Android controls.
- One compact test arena.
- Basic weapon firing, reload, hit detection, health, elimination, and match restart.
- One AI opponent with patrol, detection, pursuit, aiming, firing, and simple cover behavior.
- Offline match flow with no network dependency.

## Milestone 2 — Bot battle royale
- 50-player match simulation (one human and up to 49 bots).
- Spawn/parachute phase, loot pickups, inventory, healing, safe-zone movement, and bot-vs-bot combat.
- Difficulty presets: Easy, Normal, Hard, Expert.

## Milestone 3 — Online
- 1v1 and 50-player matchmaking.
- Dedicated authoritative servers; clients must not decide trusted combat outcomes.
- Bot backfill for unfilled slots, with clear separation between real players and bots.
- Reconnect handling, match results, and basic anti-cheat validation.

## Milestone 4 — Android quality
- Touch controls, scalable graphics settings, performance profiling, memory budgets, device testing, and signed release builds.

## Architecture direction
Use Unreal Engine 5 with C++ for core gameplay/network authority and Blueprint for iteration. Keep gameplay systems modular: Player, Combat, Inventory, AI, Match, Zone, and Online services.

## Build prerequisites
A compatible Unreal Engine 5 installation and Android toolchain are required to produce a real Android package. GitHub Actions can automate builds only when a properly licensed and provisioned Unreal build environment is available.
