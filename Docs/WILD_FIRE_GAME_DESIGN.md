# WILD FIRE — Master Game Design

## Product identity
- Working title: WILD FIRE
- Genre: original third-person action shooter with survival and battle-royale modes
- First platform: Android
- Engine target: Unreal Engine 5.4
- Visual direction: grounded, realistic, cinematic modern action; not a Free Fire reskin
- Core palette: charcoal/black, ember orange, restrained red, neutral steel
- Camera: third-person as the default; first-person can be evaluated later
- Design principle: readable combat, responsive controls, fair progression, scalable performance

## Core pillars
1. Responsive third-person movement and shooting.
2. Offline play that does not require a network connection.
3. Believable bots that navigate, fight, take cover, reload, heal and survive the zone.
4. Distinct locations with strong visual identities and different combat rhythms.
5. Online play built on server-authoritative rules rather than trusting clients.
6. Android-first controls and performance profiles.

## Modes
### Offline
- Solo Duel: one human versus one bot.
- Survival 50: one human versus up to 49 bots.
- Training range: movement, aiming, recoil and weapon practice.
- Mission scenarios: objective-based PvE missions.

### Online (later milestone)
- Online Duel: 1v1 matchmaking.
- Battle Royale: up to 50 human and/or bot participants.
- Team Deathmatch.
- Squad Battle.
- Custom Rooms.
- Ranked Battle.

Bots may backfill open slots when configured. The match must clearly distinguish bots from real players in internal state and results.

## Initial world map roster
1. LOST ISLAND — tropical coast, jungle, village, harbor and military outpost; balanced engagements.
2. DEAD CITY — abandoned urban district, rooftops, tunnels and garages; close-quarters combat.
3. FROST PEAK — snowy mountain, frozen lake, research station and bunkers; visibility and long-range play.
4. DUSTLAND — desert settlement, canyon, refinery and highway; open engagements and vehicle routes.
5. IRON PORT — cargo docks, warehouses, ships and containers; tactical close-range combat.
6. WILD VALLEY — forest, river, waterfall, mountain village and camps; exploration and ambushes.

Map roster is a design target, not a claim that these levels or assets already exist. Build one small greybox arena first, then a polished vertical-slice map before expanding.

## First playable milestone
Deliver a reliable offline 1v1 vertical slice:
- Third-person player character and follow camera.
- Keyboard/controller development input plus Android touch controls.
- Movement, camera look, aim, fire, reload and weapon feedback.
- Health, damage, elimination and restart loop.
- One bot with navigation, detection, pursuit, ranged attack and basic cover.
- One compact test arena with collision and navigation mesh.
- Minimal readable HUD and match state.
- Android package only after the Unreal project compiles and is tested on a device.

## Planned follow-on systems
- Loot, inventory, healing and weapon pickups.
- 50-participant offline simulation and bot-vs-bot behavior.
- Deployment/parachute, safe zone and match flow.
- Vehicles and map-specific weather/lighting.
- Character customization, cosmetics, missions, XP, ranks and profiles.
- Matchmaking, private rooms, dedicated authoritative servers, reconnect and anti-cheat.
- Audio, animation, accessibility and graphics-quality profiles.

## Bot behavior requirements
Bots should use navigation and a state-driven decision system: spawn/land, search/loot, patrol, investigate, engage, seek cover, reload, heal, retreat from danger, move toward safe zone and re-engage. Difficulty changes perception, reaction time, aim error and tactical choices; it must not simply grant unfair health or damage.

## Android quality targets
- Scalable Low / Medium / High quality presets.
- Target 30 FPS on supported low-tier devices and 60 FPS on capable devices; higher rates only where stable.
- Adjustable touch HUD, sensitivity, aim/fire layout and accessibility options.
- Profile CPU/GPU, memory, thermal behavior and battery usage on real devices.
- Keep downloads and memory use practical for mobile.

## Technical architecture
Use Unreal Engine 5 C++ for core gameplay and networking foundations, with Blueprint for content iteration. Keep systems modular: Player, Combat, Weapon, BotAI, Match, Inventory, Zone, Vehicle, UI and Online.

Online combat outcomes must be validated by the server. Never trust client-reported hits, damage, inventory or match results.

## Build and release truth
This repository is a development scaffold, not a finished game. A real APK requires a compatible Unreal Engine installation, Android SDK/NDK/JDK toolchain, project content, a successful Unreal Android build and device testing. A generic Gradle workflow does not package this Unreal project. Do not publish an APK as working until the actual Unreal Android package has been built and tested.
