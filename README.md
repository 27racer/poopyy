# ULTRABILL

A terminal-based 2D platformer written in C++17 using [FTXUI](https://github.com/ArthurSonzogni/FTXUI) for rendering directly in the terminal. The player navigates a side-scrolling environment with physics-based movement (walk, jump, dash) while a HUD displays HP and cooldowns in real time.

Two binaries are produced:
- **`ultrabill`** — animated main menu / title screen
- **`game`** — playable game level with live physics

---

## Architecture

```
┌──────────────────────────────────────────────────────────────────────┐
│                           ULTRABILL                                  │
│                     Terminal 2-D Platformer                          │
└──────────────────────┬───────────────────────────┬───────────────────┘
                       │                           │
          ┌────────────▼────────────┐   ┌──────────▼──────────────────┐
          │   ultrabill  (binary)   │   │      game  (binary)          │
          │   Menu / title screen   │   │      Gameplay loop           │
          └────────────┬────────────┘   └──────────┬──────────────────┘
                       │                           │
          ┌────────────▼────────────┐   ┌──────────▼──────────────────┐
          │      Menu/src/          │   │       gameloop.cpp           │
          │   main.cpp  (TUI menu)  │   │  ┌─────────────────────┐    │
          └────────────┬────────────┘   │  │  physics thread     │    │
                       │               │  │  ~60 fps (16 ms)    │    │
          ┌────────────▼────────────┐   │  └──────────┬──────────┘    │
          │     ui_constants        │   │  ┌──────────▼──────────┐    │
          │  (.hpp / .cpp)          │   │  │  FTXUI render loop  │    │
          │  Color palette +        │   │  │  Renderer +         │    │
          │  ASCII title art        │   │  │  CatchEvent         │    │
          └─────────────────────────┘   │  └─────────────────────┘    │
                                        └──────────┬──────────────────┘
                                                   │
                                        ┌──────────▼──────────────────┐
                                        │          Systems             │
                                        │  movement.cpp   (physics)   │
                                        │  render.cpp     (draw)      │
                                        │  process.cpp    (stub)      │
                                        └──────────┬──────────────────┘
                                                   │
                                        ┌──────────▼──────────────────┐
                                        │     ECS  (Entity Pool)       │
                                        │  player_entity_creator       │
                                        │  components.h                │
                                        │  up to 1 000 entities        │
                                        └──────┬─────────┬────────────┘
                                               │         │
                              ┌────────────────▼──┐  ┌───▼─────────────┐
                              │   map_assets/     │  │ resource_manager │
                              │  Playfield bounds │  │ Save / load      │
                              │  AABB collision   │  │ entities.txt     │
                              └───────────────────┘  └─────────────────┘
                                                   │
                                        ┌──────────▼──────────────────┐
                                        │     deps/ftxui  (submodule) │
                                        │  Screen · DOM · Component   │
                                        └─────────────────────────────┘
```

**Data flow (game binary)**

1. `gameloop.cpp` boots the ECS (`create_list`), spawns the player entity with components, and starts a background physics thread.
2. The physics thread calls `movement.cpp` functions each tick to update `velocity[]` and `position[]`, then calls `apply_map_collision` to clamp the player inside the playfield.
3. After each physics tick it posts a `Custom` event to the FTXUI screen, triggering a re-render.
4. `render.cpp` reads the ECS arrays directly and draws collider outlines and player sprites onto an FTXUI `Canvas`.
5. `CatchEvent` in the main thread translates key presses into atomic flags consumed by the physics thread.

---

## Folder Structure

```
2113_Group136/
├── Makefile                              # Build rules for both binaries
├── gameloop.cpp                          # Entry point for the game binary
│
├── Menu/
│   └── src/
│       ├── main.cpp                      # Entry point for the menu binary
│       ├── ui_constants.hpp              # Shared colour palette + title declaration
│       └── ui_constants.cpp              # Colour definitions, ASCII art, RepeatChar()
│
├── resources/
│   ├── map_assets/
│   │   ├── map.h                         # create_map() / apply_map_collision() API
│   │   └── map.cpp                       # Playfield box entity + AABB wall collision
│   │
│   └── player_entity/
│       ├── include/
│       │   ├── components.h              # ECS component structs + physics constants
│       │   └── player_entity_creator.h   # Entity pool API (create / destroy / add_*)
│       └── src/
│           ├── player_entity_creator.cpp # Flat-array ECS and free-list allocator
│           └── components.cpp            # (placeholder — reserved for future logic)
│
├── systems/
│   ├── movement.h                        # Movement enum + velocity function signatures
│   ├── movement.cpp                      # Acceleration, gravity, jump impulse, dash
│   ├── render.h                          # render_frame() signature
│   ├── render.cpp                        # FTXUI canvas renderer for entities
│   └── process.cpp                       # (placeholder — reserved for game-loop logic)
│
├── resource_manager/
│   ├── current_state.h                   # save / load / update_components() API
│   ├── current_state.cpp                 # Reads entities.txt, populates ECS, writes save
│   ├── entities.txt                      # Flat-text entity definitions loaded at startup
│   └── .gitkeep                          # Keeps directory tracked before files exist
│
├── deps/
│   └── ftxui/                            # FTXUI git submodule (terminal UI library)
│
└── build/                                # Compiled object files (generated — not in VCS)
```

---

## File Descriptions

### Root

| File | Role |
|---|---|
| `Makefile` | Defines `ultrabill` and `game` build targets, lists which FTXUI source files to compile, sets include paths and C++17 flags. Run `make` to build both binaries. |
| `gameloop.cpp` | Main entry point for the `game` binary. Creates the ECS pool, spawns one player entity, starts a ≈60 fps physics thread, and drives the FTXUI render loop. Handles keyboard input via atomic flags shared with the physics thread. |

### Menu/src/

| File | Role |
|---|---|
| `main.cpp` | Entry point for the `ultrabill` binary. Renders an animated title screen with a navigable 5-item menu (New Game, Continue, Levels, Settings, Quit). A background thread drives cursor blinking and scanline animation at 120 ms intervals. |
| `ui_constants.hpp` | Declares the shared colour constants (`kGold`, `kOrange`, `kRed`, `kDim`, `kWhite`, `kGray`, `kBgDark`), the `kTitle` ASCII-art banner, and the `RepeatChar()` utility. Included by both binaries. |
| `ui_constants.cpp` | Provides the definitions of all constants declared in `ui_constants.hpp`. Centralises the visual palette so both the menu and game HUD stay consistent. |

### resources/map_assets/

| File | Role |
|---|---|
| `map.h` | Public API for the map module: `create_map()` registers the playfield boundary as an ECS entity; `apply_map_collision()` clamps any entity inside every active `Collider`. |
| `map.cpp` | Implements the two functions above. Uses `std::clamp`-style logic: horizontal position is bounded by the collider walls; vertical position is bounded by ceiling and floor, with vertical velocity zeroed on landing. |

### resources/player_entity/

| File | Role |
|---|---|
| `include/components.h` | Defines all ECS component structs (`Position`, `Velocity`, `Health`, `Bounding`, `Weapon`, `Collider`) and compile-time physics constants (`GRAVITY`, `ACCEL`, `MAX_PLAYER_ENTITIES`). |
| `include/player_entity_creator.h` | Declares the entity pool: parallel `bool has_*[]` presence arrays, component value arrays, the free-list, and functions for creating/destroying entities and attaching components. |
| `src/player_entity_creator.cpp` | Implements the flat-array ECS. `create_list()` initialises the free-list; `create_entity()` finds the first free slot; `destroy_entity()` clears all component flags and returns the slot; `add_*` functions write into the component arrays. |
| `src/components.cpp` | Currently a placeholder. Intended for any future component-level logic that does not belong in the header. |

### systems/

| File | Role |
|---|---|
| `movement.h` | Declares the `Movement` enum (`Left`, `Right`, `Jump`, `Dash`, `Idle`) and the `velocity_x` / `velocity_y` function signatures. |
| `movement.cpp` | Implements horizontal acceleration (clamped to a caller-supplied speed limit), dash (6× speed burst), and vertical physics: jump gives an upward impulse only from the ground; gravity (`GRAVITY * 0.005f` per tick) accumulates downward velocity otherwise. |
| `render.h` | Declares `render_frame(canvas_w, canvas_h)` which returns a single FTXUI `Element`. |
| `render.cpp` | Iterates over the ECS arrays each frame. Draws each `Collider` entity as a box outline in orange and each non-collider entity with a `Position` as a two-cell gold sprite. |
| `process.cpp` | Currently a placeholder. Reserved for higher-level game-loop processing (enemy AI, event dispatch, etc.). |

### resource_manager/

| File | Role |
|---|---|
| `current_state.h` | Declares the serialisation interface: `read_entity_file()`, `update_components()`, and `save_file()`, plus the `entities` token table. |
| `current_state.cpp` | `read_entity_file()` tokenises a plain-text file into `entities`; `update_components()` calls `create_entity()` for each row; `save_file()` opens `save.txt` for writing (stub — content not yet implemented). |
| `entities.txt` | Flat-text definition of the initial entity set (one entity per line, space-separated tokens). Currently contains a single `player_1` entry. |

### deps/

| Path | Role |
|---|---|
| `deps/ftxui/` | FTXUI git submodule. Provides the `screen`, `dom`, and `component` modules used for rendering, layout, and interactive terminal input. Initialised with `git submodule update --init --recursive` (called automatically by `make`). |

---

## Build & Run

**Prerequisites**: `g++` with C++17 support, `make`, `git`.

```bash
# Clone (with submodule)
git clone --recurse-submodules <repo-url>
cd 2113_Group136

# Build both binaries
make

# Run the main menu
./ultrabill

# Run the game level
./game
```

**Controls (game)**

| Key | Action |
|---|---|
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `W` / `Space` | Jump |
| `E` | Dash |
| `Q` / `Esc` | Quit |

**Controls (menu)**

| Key | Action |
|---|---|
| `W` / `↑` | Move selection up |
| `S` / `↓` | Move selection down |
| `Enter` / `Q` | Confirm / quit |

---

## Dependencies

| Dependency | Version | Purpose |
|---|---|---|
| [FTXUI](https://github.com/ArthurSonzogni/FTXUI) | submodule | Terminal UI (screen, DOM, interactive components) |
| C++17 standard library | — | `<thread>`, `<atomic>`, `<chrono>`, `<mutex>` for the game loop |
