# WILD FIRE — Complete Game Specification

WILD FIRE is being developed as one complete game, not as a sequence of user-facing prototype releases. The target is a polished Android-first third-person action shooter with a coherent visual identity, complete offline content, online multiplayer, and one final packaged release.

## Product identity
- Original title and brand: WILD FIRE.
- Engine: Unreal Engine 5.4.
- Camera: third-person.
- Art direction: grounded modern action, cinematic lighting, steel/charcoal surfaces, ember orange and restrained red.
- Android-first with scalable quality, responsive touch controls, and controller support where available.
- Original maps, characters, UI, iconography, sound and world design. Do not copy Free Fire assets or interface.

## Complete game modes

### Offline
- Solo Duel: one player versus one bot.
- Survival 50: one player and up to 49 bots.
- Training Range: movement, aim, recoil, weapons and practice targets.
- PvE Operations: objective-based missions with enemy groups and mission rewards.

### Online
- 1v1 Duel.
- 50-player Battle Royale.
- Solo, Duo and Squad queues.
- Team Deathmatch.
- Custom Rooms.
- Ranked play and seasonal results.
- Bot backfill for unfilled slots, clearly distinguished from human players.

## Original map collection

1. **LOST ISLAND** — tropical coast, dense jungle, fishing village, harbor, airstrip and military outpost. Mixed sightlines and balanced engagements.
2. **DEAD CITY** — abandoned high-rise district, rooftops, underground station, tunnels, garages and shopping blocks. Close-quarters combat and vertical routes.
3. **FROST PEAK** — snowy mountain, frozen lake, research station, cable routes and fortified bunkers. Long-range sightlines, weather and tactical interiors.
4. **DUSTLAND** — desert settlement, canyon, refinery, highway, quarry and roadside compounds. Open engagements and vehicle routes.
5. **IRON PORT** — cargo docks, container yards, warehouses, cranes, ships and maintenance tunnels. Dense tactical combat with layered cover.
6. **WILD VALLEY** — forest, river, waterfall, mountain village, logging camp and hidden trails. Exploration, ambushes and varied elevation.

Each map needs its own geometry, landmarks, traversal routes, loot distribution, lighting, ambience, weather variants and performance profile.

## Player, combat and equipment
- Character selection and appearance customisation.
- Responsive third-person locomotion, sprint, crouch, jump, vault and contextual traversal.
- Weapon families: assault rifles, SMGs, shotguns, sniper rifles, marksman rifles, pistols, heavy weapons and melee.
- Weapon pickups, attachments, ammunition, reloads, recoil, fire modes and hit feedback.
- Throwables and tactical support equipment.
- Health, armour, healing, down/elimination rules and match spectating.
- Vehicles: cars, jeeps, motorcycles, armoured transports, boats and map-appropriate aircraft.
- Loot, inventory, equipment slots, loadouts and cosmetic inventory.

## Bot intelligence
Bots must use a state-driven system covering deployment, search, loot, patrol, investigate, engage, reposition, seek cover, reload, heal, retreat from danger, move toward the safe zone and re-engage. Bots can fight other bots and human players. Difficulty changes perception, reaction time, aim error and tactical choices, not unfair health or damage.

## Match and progression systems
- Matchmaking, parties, friends, invitations and private rooms.
- Safe-zone timing, match phases, spawn/deployment and end-of-match results.
- XP, player levels, missions, achievements, ranks, seasons and events.
- Character cosmetics, weapon cosmetics, emotes and optional battle-pass progression.
- Settings for graphics, frame rate, audio, controls, sensitivity, HUD layout, language and accessibility.

## Mobile presentation
- Complete lobby, mode selection, matchmaking, character, loadout, inventory, store, missions, rank, friends, results and settings screens.
- In-match HUD for movement, camera look, aim, fire, reload, jump, crouch, sprint, inventory, map and team communication.
- Adjustable touch layout and sensitivity.
- Low / Medium / High graphics profiles, scalable effects and texture quality.
- Stable 30 FPS on supported entry-level devices and 60 FPS on capable devices, subject to real-device profiling.

## Online architecture and integrity
Use dedicated authoritative servers for online matches. The server validates movement, hits, damage, inventory, loot, match state and results. Clients must not be trusted to report authoritative combat outcomes. Support reconnects, match recovery, basic abuse detection and clear separation of bot/human identity.

## Repository and build truth
The Unreal C++ foundation is in this repository, but the complete content and game systems are not yet finished. A valid Android release requires Unreal Engine 5.4, a compatible Android SDK/NDK/JDK toolchain, authored game content, a successful Unreal package and real-device testing. The removed Java/Gradle sample was not the requested game and must not be used as a substitute APK.

The release goal is one complete WILD FIRE Android package, with the WILD FIRE app icon and branding included.
