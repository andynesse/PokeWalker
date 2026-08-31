# PokeWalker Project - Completion Plan

## Overview
The project has a solid foundation (event system, hardware, UI framework). The plan below maps all remaining work to reach the "finished" state shown in the user's architecture diagram, organized into 4 focus areas with explicit dependencies and parallelism.

---

## PHASE 1: Core Game Loop & Persistence Foundation
**Goal**: Enable game state to survive reboot, and connect step detection to meaningful Pokemon growth.
**Blocker status**: Everything else depends on this working.

### 1.1 Implement GameSave Persistence
- **Implement save/load in Game class** ([game.cpp](src/app/game/game.cpp) / [game.h](src/app/game/game.h))
  - Add methods: `saveGame()`, `loadGame()`, `initializeNewGame()`
  - Serialize `GameState` (steps, time, activePokemon, encounters) to LittleFS
  - Use binary format with CRC checksum for reliability
  - Auto-save after significant events (step milestone, catch, level up)
- **Call loadGame() in Application::init()** ([application.cpp](src/app/application.cpp))
- **Test**: Boot → play → power off → boot → verify state restored

### 1.2 Complete Pokemon System Structure
- **Expand [pokemon.h](src/app/game/pokemon/pokemon.h)**:
  - Add species enum (Bulbasaur, Charmander, Squirtle, Staryu, etc.) — at least 5-10 species
  - Add base stats (HP, ATK, DEF, SPD, SP_ATK, SP_DEF) for each species
  - Add sprite IDs mapping (which file in `/sprites/slot*.bin` for each species)
  - Track individual Pokemon: currentHP, exp, level, status, nickname
- **Create Pokemon factory/database** (new file: `src/app/game/pokemon/pokemon_data.h`)
  - Lookup base stats by species
  - Calculate derived stats (current level from exp)
  - Generate new Pokemon with proper initialization

### 1.3 Wire Steps → Pokemon Growth
- **Modify [game_step_event_handler.cpp](src/app/game/game_step_event_handler.cpp)**:
  - On step event, increment `activePokemon.exp` (e.g., 1 exp per step)
  - Check if level-up occurred → trigger level-up event
  - Cap exp at max for current level
- **Add `GameLevelUpEvent`** to [game_events.h](src/app/events/game_events.h)
  - Includes Pokemon ID and new level
  - UI listens for this to display notification

### 1.4 Initialize Active Pokemon on Game Start
- **Modify Game::initializeNewGame()** or startup flow:
  - Create first Pokémon (e.g., Charmander) at level 1
  - Set as active
  - Save to state

**Dependencies**: None (can start immediately)
**Parallelism**: 1.2 and 1.1 can start in parallel; 1.3 waits on both; 1.4 is final

---

## PHASE 2: Core Game Features
**Goal**: Implement catching, encounters, inventory, and progression systems.
**Blocker status**: Blocks detailed UI work, enables emergent gameplay.

### 2.1 Random Encounters System
- **Create new file: `src/app/game/encounters/encounter_manager.h`**
  - Tracks encounter rates by area (e.g., 1 encounter per 500 steps)
  - Stores wild Pokemon pool per area
  - Maintains encounter queue
- **Integrate into Game::update()**:
  - Check step counters against encounter thresholds
  - Randomly generate wild Pokemon when threshold hit
  - Emit `GameEncounterEvent` (wild Pokemon, stats, sprite)
- **UI listens**: Show encounter screen when event fires

### 2.2 Pokemon Catching Mechanic
- **Create: `src/app/game/encounters/catch_handler.h`**
  - Catch probability based on:
    - Player Pokémon level vs. wild Pokémon level
    - Current HP ratio of wild Pokémon
    - Random luck factor
  - Button press (during encounter) → attempt catch
  - Success: add to inventory, emit `GameCatchEvent`
  - Failure: wild Pokémon flees, emit `GameEncounterFledEvent`
- **Wire to Button Events**: 
  - Detect button press during encounter via [button_event_adapter.cpp](src/app/input/button_event_adapter.cpp)
  - Route to catch handler

### 2.3 Inventory/Party System
- **Expand GameState** to track:
  - `partyPokemon[]` (6 Pokémon max)
  - `activePokemonIndex` (which one is active)
- **Create: `src/app/game/inventory/party_manager.h`**
  - `addToPokémon()`, `removePokémon()`, `switchActive()`
  - Prevent duplicate catches (or allow with ID tracking)
- **Persist in GameSave** (depends on 1.1)

### 2.4 Area/Route Progression
- **Define areas** (new file: `src/app/game/world/areas.h`):
  - Early game: Route 1 (Bulbasaur, Charmander, Squirtle) — available immediately
  - Mid game: Route 2+ (unlock at level 10, 20, etc.)
  - End game: Legendary areas
- **Track unlockedAreas in GameState** (field already exists in GameSave)
- **Encounter pool changes per area**
- **UI reflects current area** (HomeScreen shows "Route 1" etc.)

**Dependencies**: 2.1 and 2.2 can start in parallel; 2.3 waits on both; 2.4 waits on 2.1
**Blocker on**: Full gameplay feels incomplete without this
**From Phase 1**: Requires 1.1 (persistence), 1.3 (level tracking)

---

## PHASE 3: UI Refinement & Game State Display
**Goal**: Render all game state to screen; make UI feel alive.
**Blocker status**: Cosmetic/polish phase but essential for user experience.

### 3.1 Polish HomeScreen
- **Modify [home_screen.cpp](src/app/ui/screens/home_screen.cpp)**:
  - Display active Pokémon sprite (from SpriteManager, using Pokemon::spriteID)
  - Show Pokémon name and level
  - Show current XP bar / progress to next level
  - Keep step count display
  - Layout: sprite (top), name/level (middle), XP bar (bottom), steps (footer)
- **Test**: Load sprite correctly, update on level-up event

### 3.2 Create Pokemon Info Screen
- **New screen: `src/app/ui/screens/pokemon_info_screen.cpp/h`**
  - Display all stats: HP, ATK, DEF, SPD, SP_ATK, SP_DEF
  - Moveset (stub for now, can leave empty)
  - Encounter log (optional: list wild Pokémon seen)
- **Add to MenuScreen** navigation

### 3.3 Create Party Screen
- **New screen: `src/app/ui/screens/party_screen.cpp/h`**
  - List all 6 party slots
  - Show name/level of each caught Pokémon
  - Button action to switch active Pokémon
- **Add to MenuScreen** navigation

### 3.4 Create Encounter Screen
- **New screen: `src/app/ui/screens/encounter_screen.cpp/h`**
  - Triggered by `GameEncounterEvent`
  - Display wild Pokémon sprite + name + level
  - Show "Press button to catch" hint
  - On button: trigger catch, show success/fail animation
  - Auto-hide on catch/flee
- **Wire event listener** in UIController

### 3.5 Refactor SettingsScreen
- **Decision**: Remove unused sprite rendering OR make it functional
  - **Option A** (recommended): Remove it — UI is for game, not display testing
  - **Option B**: Rename to "Gallery" and display all caught Pokémon sprites
- **If keeping**: Implement actual settings (brightness, sound toggle, etc.)
- **If removing**: Delete [settings_screen.cpp/h](src/app/ui/screens/settings_screen.cpp)

### 3.6 Improve MenuScreen Navigation
- **Modify [menu_screen.cpp](src/app/ui/screens/menu_screen.cpp)**:
  - Add clearer visual indication of current selection
  - Smooth scrolling if >4 options
  - Options: Home, Party, Info, Settings, (Save/Quit?)

**Dependencies**: 3.1 waits on 1.3 (Pokemon rendering); 3.2/3.3/3.4 wait on 2.x (game features); 3.5 is independent; 3.6 is independent
**Parallelism**: 3.2, 3.3, 3.4, 3.5, 3.6 can run in parallel once 2.x is done
**From Phases 1-2**: Requires all of Phase 1 + Phase 2 to be complete

---

## PHASE 4: Advanced Features & Polish
**Goal**: Wireless sync, advanced settings, power optimization, RTC.

### 4.1 Implement BLE Communication (if hardware supports)
- **Check [communication/ble.h](src/communication/ble.h)**: Currently empty
- **Options**:
  - **Option A**: Sync to PC (requires custom server code outside scope)
  - **Option B**: Sync to mobile app (requires companion app, out of scope)
  - **Option C**: Data logging to PC (simpler: export steps/catches/time)
- **Minimum viable**: Export GameSave binary over BLE for backup/restoration
- **Implementation**: 
  - Define BLE service UUID and characteristics
  - Advertise device name "PokeWalker"
  - On connection, expose game state for read
  - Trigger manual sync via Settings menu action

### 4.2 Advanced Persistent Settings
- **Create: `src/app/game/settings/user_settings.h`**
  - Display brightness (if OLED supports PWM)
  - Sound toggle (if buzzer/speaker added later)
  - Nickname player
  - Reset game / hard reset
- **Persist settings alongside GameSave**
- **Load on boot** via Application::init()
- **SettingsScreen implements UI** for changing these

### 4.3 Power Management
- **Investigate ESP32/Arduino sleep modes**
- **Idle timeout**: If no button press or step for 5 minutes, sleep
- **Accelerometer can wake device** (motion detection in sensor)
- **Save state before sleep**
- **Restore state on wake**

### 4.4 Real-Time Clock (RTC) Support (Optional)
- **If hardware has DS3231 or similar**:
  - Track actual date/time (not just game uptime)
  - Enable time-based events (daily encounters reset, etc.)
  - Persist datetime in GameSave
- **If no hardware**: Game time based on uptime (current approach, sufficient)

### 4.5 Code Cleanup & Documentation
- **Remove dead code**:
  - Unused button event types (BUTTON_EVENT_HELD, etc.) — or complete the implementation
  - Unused sprite test data in settings_screen
- **Standardize error handling** across game, UI, hardware layers
- **Add Doxygen comments** to public APIs
- **Create architecture doc** (use your diagram as basis)

**Dependencies**: 
- 4.1/4.2/4.3/4.4 independent of each other
- 4.5 can run anytime but best done after 1-3 complete

---

## CRITICAL FILES TO MODIFY (by phase)

### Phase 1:
- [src/app/game/game.cpp](src/app/game/game.cpp) — add save/load
- [src/app/game/game.h](src/app/game/game.h) — add save/load signatures
- [src/app/game/game_state.h](src/app/game/game_state.h) — expand Pokemon data
- [src/app/game/pokemon/pokemon.h](src/app/game/pokemon/pokemon.h) — expand struct
- [src/app/game/game_step_event_handler.cpp](src/app/game/game_step_event_handler.cpp) — wire steps → exp
- [src/app/events/game_events.h](src/app/events/game_events.h) — add GameLevelUpEvent
- [src/app/application.cpp](src/app/application.cpp) — call loadGame on init
- **New**: `src/app/game/pokemon/pokemon_data.h` — species/stats DB

### Phase 2:
- **New**: `src/app/game/encounters/encounter_manager.h`
- **New**: `src/app/game/encounters/catch_handler.h`
- **New**: `src/app/game/inventory/party_manager.h`
- **New**: `src/app/game/world/areas.h`
- [src/app/game/game_state.h](src/app/game/game_state.h) — add party/area tracking
- [src/app/game/game.cpp](src/app/game/game.cpp) — integrate encounters, catching
- [src/app/input/button_event_adapter.cpp](src/app/input/button_event_adapter.cpp) — route presses to catch
- [src/app/events/game_events.h](src/app/events/game_events.h) — add encounter/catch events

### Phase 3:
- [src/app/ui/screens/home_screen.cpp](src/app/ui/screens/home_screen.cpp) — render sprite, XP bar
- **New**: `src/app/ui/screens/pokemon_info_screen.cpp/h`
- **New**: `src/app/ui/screens/party_screen.cpp/h`
- **New**: `src/app/ui/screens/encounter_screen.cpp/h`
- [src/app/ui/ui_controller.cpp](src/app/ui/ui_controller.cpp) — wire event listeners
- [src/app/ui/screens/menu_screen.cpp](src/app/ui/screens/menu_screen.cpp) — add new screens
- **Optional**: Delete or refactor [src/app/ui/screens/settings_screen.cpp](src/app/ui/screens/settings_screen.cpp)

### Phase 4:
- [src/communication/ble.h](src/communication/ble.h) — implement BLE sync (if chosen)
- **New**: `src/app/game/settings/user_settings.h` — persistent settings
- [src/hardware/sensor.cpp](src/hardware/sensor.cpp) — add sleep wake handlers
- [src/app/application.cpp](src/app/application.cpp) — integrate power management

---

## VERIFICATION STEPS (by phase)

### Phase 1 Verification:
1. ✅ Boot device → verify steps/time reset to 0
2. ✅ Walk 100 steps → Pokémon gains 100 exp → reaches level 2
3. ✅ Power off/on → verify steps, Pokémon level persisted
4. ✅ Inspect LittleFS files: GameSave binary exists and can be parsed
5. ✅ Check logs: no save/load errors, CRC passes

### Phase 2 Verification:
1. ✅ Walk until encounter threshold (set low for testing, e.g., 50 steps)
2. ✅ Encounter screen appears with wild Pokémon sprite
3. ✅ Press button → catch attempt triggers (show success/fail)
4. ✅ Success: Pokémon added to party, inventory persists reboot
5. ✅ Navigate party screen → switch active Pokémon
6. ✅ Walk in Route 1 only → verify encounter pool correct
7. ✅ Level up active Pokémon to 10 → Route 2 unlocks → new encounters

### Phase 3 Verification:
1. ✅ HomeScreen shows sprite (correct orientation, readable)
2. ✅ HomeScreen shows name/level under sprite
3. ✅ Level-up triggers animation/notification on HomeScreen
4. ✅ XP bar fills smoothly toward next level
5. ✅ Party screen lists all caught Pokémon, switch works
6. ✅ Encounter screen + catch flow end-to-end
7. ✅ All screens render without glitches, navigation smooth
8. ✅ Button debounce still works (no accidental double-presses)

### Phase 4 Verification (if implemented):
1. ✅ BLE: Device advertises, PC/mobile connects, can read game state
2. ✅ Settings persisted across reboots, modify and verify
3. ✅ Idle 5+ min → device sleeps, accelerometer wakes it
4. ✅ RTC (if present): Datetime synced to PC, persists across sleep

---

## IMPLEMENTATION STRATEGY

### Recommended Ordering:
1. **Start Phase 1** (no dependencies, unblocks everything)
2. **Parallel**: Phase 1 (backend) + UI polish from Phase 3 (HomeScreen sprite rendering)
3. **Phase 2**: Once Phase 1 complete (encounters, catching, inventory)
4. **Phase 3**: Remaining UI screens once Phase 2 features exist
5. **Phase 4**: Polish, optimization, optional features (BLE, RTC)

### Incremental Releases (testing strategy):
- **v0.1-alpha**: Phase 1 complete — basic game loop with save/load
- **v0.2-alpha**: Phase 2 complete — full catching/gameplay loop
- **v0.3-beta**: Phase 3 complete — polished UI
- **v0.4-release**: Phase 4 complete — final features

### Quick wins (do first to build momentum):
- 1.1: Save/load (highest priority, unblocks all gameplay)
- 3.1: Render sprite on HomeScreen (most visible change)
- 2.1: Encounters (first time-loop feedback feels good)

---

## Open Decisions

1. **SettingsScreen**: Keep and implement real settings (brightness, sound, nickname) OR rename to Gallery and show caught Pokémon sprites? → **Recommendation**: Keep, implement real settings for polish

2. **Encounter frequency**: How often should random encounters happen? → **Recommendation**: Tunable, start with 1 per 500 steps, adjust via testing

3. **Catch difficulty curve**: Should wild Pokémon level scale by area/time played? → **Recommendation**: Yes — Route 1 always low level, Route 2+ increases

4. **BLE sync complexity**: Full bidirectional sync or simple backup/restore? → **Recommendation**: Start with simple (export GameSave, import to restore)

5. **Maximum party size**: 6 Pokémon (traditional) or different number? → **Recommendation**: 6 (standard, familiar)

6. **Infinite encounters or limit per area**: Can you catch duplicates? → **Recommendation**: Yes, allow duplicates (encourages grinding, team building)
