# WILD FIRE — Master Game Design

## Product identity
- Original third-person action shooter for Android first.
- Unreal Engine 5.4.
- Cinematic modern-action style using charcoal, steel, ember orange and restrained red.
- Original world, characters, maps, interface, sounds and iconography.
- WILD FIRE is a separate game identity, not a Free Fire clone.

## Player experience
The player enters a fully featured lobby, chooses a mode and map, customises their operator and loadout, then fights through responsive third-person combat. Offline modes must work without a network connection. Online modes use authoritative servers and support real players with bot backfill where configured.

## Modes

### Offline
- Solo Duel: one human against one bot.
- Survival 50: one human and up to 49 bots.
- Training Range: weapons, aim, recoil and movement practice.
- PvE Operations: objective-based missions.

### Online
- 1v1 Duel.
- 50-player Battle Royale.
- Solo, Duo and Squad queues.
- Team Deathmatch.
- Custom Rooms.
- Ranked Battle and seasonal results.

Bots can fill empty slots and must be clearly represented as bots in match state and results.

## Maps

**LOST ISLAND** — tropical coastline, jungle, fishing village, harbor, airstrip and military outpost. Balanced sightlines and mixed combat.

**DEAD CITY** — abandoned city blocks, rooftops, underground station, tunnels, garages and shopping district. Vertical and close-quarters combat.

**FROST PEAK** — snow-covered mountain, frozen lake, research station, cable routes and bunkers. Long-range engagements and harsh weather.

**DUSTLAND** — desert settlement, canyon, refinery, highway, quarry and roadside compounds. Open combat and vehicle routes.

**IRON PORT** — cargo docks, warehouses, container yards, cranes, ships and maintenance tunnels. Layered close-range tactical combat.

**WILD VALLEY** — forest, river, waterfall, mountain village, logging camp and hidden trails. Exploration, elevation and ambushes.

Every map needs unique landmarks, traversal, loot placement, lighting, ambience, weather variants and mobile performance tuning.

## Combat and equipment
- Customisable operators and cosmetic inventory.
- Assault rifles, SMGs, shotguns, sniper rifles, marksman rifles, pistols, heavy weapons and melee.
- Attachments, fire modes, recoil, reloads, ammunition and hit feedback.
- Grenades and tactical equipment.
- Health, armour, healing, elimination, spectating and match results.
- Vehicles including cars, jeeps, motorcycles, armoured transports, boats and aircraft.

## Bot intelligence
Bots use state-driven decisions for deployment, searching, looting, patrolling, investigating, engaging, taking cover, repositioning, reloading, healing and surviving the safe zone. Bots can fight one another. Difficulty adjusts awareness, reaction time, accuracy and tactics rather than granting unfair damage or health.

## Lobby and interface
The full lobby includes Play, Characters, Loadout, Inventory, Store, Missions, Rank, Friends, Events and Settings. Match UI includes health, armour, ammo, weapon selection, minimap, alive count, kill feed, squad status, map, movement, camera, aim, fire, reload, jump, crouch, sprint and inventory controls.

## Progression
XP, levels, missions, achievements, ranks, seasons, events, cosmetic collections and optional battle-pass progression.

## Mobile performance
- Scalable Low / Medium / High settings.
- Target stable 30 FPS on supported entry-level devices and 60 FPS on capable devices.
- Adjustable touch HUD and sensitivity.
- Profile memory, CPU/GPU, thermal behavior and battery on real devices.

## Technical architecture
Unreal Engine C++ for core gameplay and networking, with Blueprint for content iteration. Keep systems modular: Player, Combat, Weapon, Inventory, BotAI, Match, Zone, Vehicle, UI and Online. Dedicated servers validate online hits, damage, inventory and match results.

## Current implementation status
The repository currently contains an Unreal C++ foundation and design/configuration files. It does not yet contain finished maps, character/weapon art, animation, complete mobile HUD, full inventory, vehicles, online services or a verified Android APK. The WILD FIRE logo source is stored in the Branding directory. The old 2D Java/Gradle sample has been removed to prevent it being mistaken for the intended game.
