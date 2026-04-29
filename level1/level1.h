#pragma once
#include <cstdint>
#include <string>

enum class GameState { Playing, PlayerDead, LevelComplete };

// Per-enemy movement behaviour.
enum class EnemyBehavior : uint8_t { WalkLeft, Patrol, Chase };

struct Level1State {
    uint32_t  player_id           = UINT32_MAX;
    uint32_t  map_id              = UINT32_MAX;

    // Platform IDs generated at init time (Warrens layout)
    static constexpr int MAX_PLATFORMS = 3;
    uint32_t  platform_ids[MAX_PLATFORMS] = {};
    int       num_platforms        = 0;

    int       enemies_spawned      = 0;
    int       enemies_killed       = 0;
    int       spawn_timer          = 0;
    int       shoot_cooldown       = 0;
    int       invincibility_timer  = 0;
    GameState game_state           = GameState::Playing;

    static constexpr int   TOTAL_ENEMIES        = 10;
    static constexpr int   SPAWN_INTERVAL       = 120;  // ticks (~2 s @ 60 fps)
    static constexpr int   SHOOT_INTERVAL       = 8;    // ticks  (~7.5 shots/s)
    static constexpr int   INVINCIBILITY_FRAMES = 60;   // 1 s grace after hit
    static constexpr float BASE_ENEMY_SPEED     = 0.10f;
    static constexpr float BULLET_SPEED         = 2.5f;
};

// Call once after creating player and map entities.
void level1_init(Level1State& lvl, uint32_t player, uint32_t map_box);

// Call every game tick inside the physics lock.
// shoot=true fires a bullet.  Returns false once won or lost.
bool level1_update(Level1State& lvl, bool shoot);

// Short string for the status bar (empty while Playing).
std::string level1_status(const Level1State& lvl);
