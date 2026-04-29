#include "level1.h"
#include "entity_tags.h"
#include "player_entity_creator.h"
#include "platform.h"
#include <algorithm>
#include <cmath>
#include <string>

// ── Per-entity enemy AI data (parallel to ECS, owned by level1) ─────────────
static EnemyBehavior enemy_behavior[MAX_ENTITIES] = {};
static float         patrol_min_x[MAX_ENTITIES]   = {};
static float         patrol_max_x[MAX_ENTITIES]   = {};

// ── Helpers ──────────────────────────────────────────────────────────────────

static void generate_platforms(Level1State& lvl) {
    const Collider& mc = collider[lvl.map_id];
    int mw    = mc.w;
    int mx    = mc.x;
    int my    = mc.y;
    int floor = my + mc.h - 1;  // game-unit floor level

    // ── Warrens layout: three ledges at different heights ────────────────────
    // Platform 1 – left ledge (low)
    int p1w = std::max(8, mw * 16 / 100);
    int p1x = mx + mw * 18 / 100;
    int p1y = floor - 5;
    lvl.platform_ids[0] = create_platform(p1x, p1y, p1w, 1);

    // Platform 2 – centre ledge (mid)
    int p2w = std::max(7, mw * 13 / 100);
    int p2x = mx + mw * 44 / 100;
    int p2y = floor - 4;
    lvl.platform_ids[1] = create_platform(p2x, p2y, p2w, 1);

    // Platform 3 – right ledge (slightly elevated)
    int p3w = std::max(6, mw * 11 / 100);
    int p3x = mx + mw * 65 / 100;
    int p3y = floor - 6;
    lvl.platform_ids[2] = create_platform(p3x, p3y, p3w, 1);

    lvl.num_platforms = 3;
}

static uint32_t spawn_bullet(float x, float y) {
    uint32_t b = create_entity();
    add_position(b, x + 1.0f, y);
    add_velocity(b, Level1State::BULLET_SPEED, 0.0f);
    entity_tag[b] = EntityTag::Bullet;
    return b;
}

// Spawn enemy number `wave_idx` (0-based).  Each index has a fixed behaviour
// to create a predictable progression across the ten-enemy wave.
static uint32_t spawn_enemy(Level1State& lvl, int wave_idx) {
    const Collider& mc    = collider[lvl.map_id];
    int right_edge        = mc.x + mc.w - 2;
    int floor_y           = mc.y + mc.h - 1;

    uint32_t e = create_entity();
    add_health(e, 1);
    add_bounding(e, 1, 1, false);
    entity_tag[e] = EntityTag::Enemy;

    // Reset AI data for this slot
    enemy_behavior[e] = EnemyBehavior::WalkLeft;
    patrol_min_x[e]   = 0.0f;
    patrol_max_x[e]   = 0.0f;

    switch (wave_idx) {
    // ── Wave 1: simple ground troops ─────────────────────────────────────
    case 0: case 1: case 3:
        add_position(e, (float)right_edge, (float)floor_y);
        add_velocity(e, -Level1State::BASE_ENEMY_SPEED, 0.0f);
        enemy_behavior[e] = EnemyBehavior::WalkLeft;
        break;

    // ── Wave 2: platform patrol on ledge 1 ───────────────────────────────
    case 2:
        if (lvl.num_platforms > 0 && entity_alive(lvl.platform_ids[0])) {
            const Collider& pc = collider[lvl.platform_ids[0]];
            float spawn_x = (float)(pc.x + 1);
            float spawn_y = (float)(pc.y - 1);   // one unit above platform top
            add_position(e, spawn_x, spawn_y);
            add_velocity(e, Level1State::BASE_ENEMY_SPEED, 0.0f);
            enemy_behavior[e] = EnemyBehavior::Patrol;
            patrol_min_x[e]   = (float)(pc.x + 1);
            patrol_max_x[e]   = (float)(pc.x + pc.w - 2);
        } else {
            add_position(e, (float)right_edge, (float)floor_y);
            add_velocity(e, -Level1State::BASE_ENEMY_SPEED, 0.0f);
        }
        break;

    // ── Wave 3: ground patrol ────────────────────────────────────────────
    case 4:
        add_position(e, (float)(mc.x + mc.w * 60 / 100), (float)floor_y);
        add_velocity(e, -Level1State::BASE_ENEMY_SPEED * 0.9f, 0.0f);
        enemy_behavior[e] = EnemyBehavior::Patrol;
        patrol_min_x[e]   = (float)(mc.x + mc.w * 28 / 100);
        patrol_max_x[e]   = (float)(mc.x + mc.w * 65 / 100);
        break;

    // ── Wave 4: platform patrol on ledge 2 ───────────────────────────────
    case 5:
        if (lvl.num_platforms > 1 && entity_alive(lvl.platform_ids[1])) {
            const Collider& pc = collider[lvl.platform_ids[1]];
            float spawn_x = (float)(pc.x + pc.w / 2);
            float spawn_y = (float)(pc.y - 1);
            add_position(e, spawn_x, spawn_y);
            add_velocity(e, -Level1State::BASE_ENEMY_SPEED, 0.0f);
            enemy_behavior[e] = EnemyBehavior::Patrol;
            patrol_min_x[e]   = (float)(pc.x + 1);
            patrol_max_x[e]   = (float)(pc.x + pc.w - 2);
        } else {
            add_position(e, (float)right_edge, (float)floor_y);
            add_velocity(e, -Level1State::BASE_ENEMY_SPEED, 0.0f);
        }
        break;

    // ── Wave 5: chasers ──────────────────────────────────────────────────
    case 6: case 8:
        add_position(e, (float)right_edge, (float)floor_y);
        add_velocity(e, -Level1State::BASE_ENEMY_SPEED * 1.6f, 0.0f);
        enemy_behavior[e] = EnemyBehavior::Chase;
        break;

    // ── Platform 3 patrol ────────────────────────────────────────────────
    case 7:
        if (lvl.num_platforms > 2 && entity_alive(lvl.platform_ids[2])) {
            const Collider& pc = collider[lvl.platform_ids[2]];
            add_position(e, (float)(pc.x + 1), (float)(pc.y - 1));
            add_velocity(e, Level1State::BASE_ENEMY_SPEED, 0.0f);
            enemy_behavior[e] = EnemyBehavior::Patrol;
            patrol_min_x[e]   = (float)(pc.x + 1);
            patrol_max_x[e]   = (float)(pc.x + pc.w - 2);
        } else {
            add_position(e, (float)right_edge, (float)floor_y);
            add_velocity(e, -Level1State::BASE_ENEMY_SPEED * 1.2f, 0.0f);
            enemy_behavior[e] = EnemyBehavior::Chase;
        }
        break;

    // ── Boss (wave_idx 9): 3 HP, slower but tough ────────────────────────
    case 9:
        add_health(e, 3);   // overrides the 1 HP set above
        add_position(e, (float)right_edge, (float)floor_y);
        add_velocity(e, -Level1State::BASE_ENEMY_SPEED * 0.65f, 0.0f);
        enemy_behavior[e] = EnemyBehavior::WalkLeft;
        break;

    default:
        add_position(e, (float)right_edge, (float)floor_y);
        add_velocity(e, -Level1State::BASE_ENEMY_SPEED, 0.0f);
        break;
    }

    return e;
}

// ── Public API ───────────────────────────────────────────────────────────────

void level1_init(Level1State& lvl, uint32_t player, uint32_t map_box) {
    lvl.player_id   = player;
    lvl.map_id      = map_box;
    lvl.spawn_timer = Level1State::SPAWN_INTERVAL; // first enemy spawns on tick 1

    entity_tag[player]  = EntityTag::Player;
    entity_tag[map_box] = EntityTag::Map;
    add_health(player, 3);

    generate_platforms(lvl);
}

bool level1_update(Level1State& lvl, bool shoot) {
    if (lvl.game_state != GameState::Playing) return false;

    // ── Spawn next enemy on schedule ─────────────────────────────────────────
    if (lvl.enemies_spawned < Level1State::TOTAL_ENEMIES) {
        lvl.spawn_timer++;
        if (lvl.spawn_timer >= Level1State::SPAWN_INTERVAL) {
            spawn_enemy(lvl, lvl.enemies_spawned);
            lvl.enemies_spawned++;
            lvl.spawn_timer = 0;
        }
    }

    // ── Player shooting ───────────────────────────────────────────────────────
    if (lvl.shoot_cooldown > 0) lvl.shoot_cooldown--;
    if (shoot && lvl.shoot_cooldown == 0 && entity_alive(lvl.player_id)) {
        spawn_bullet(position[lvl.player_id].x, position[lvl.player_id].y);
        lvl.shoot_cooldown = Level1State::SHOOT_INTERVAL;
    }

    const Collider& mc = collider[lvl.map_id];
    float map_left     = (float)(mc.x + 1);
    float map_right    = (float)(mc.x + mc.w - 1);

    // ── Move bullets; remove if they leave the arena ──────────────────────────
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || entity_tag[id] != EntityTag::Bullet) continue;
        position[id].x += velocity[id].dx;
        if (position[id].x >= map_right) {
            entity_tag[id] = EntityTag::None;
            destroy_entity(id);
        }
    }

    // ── Move enemies according to their behaviour ─────────────────────────────
    float px = entity_alive(lvl.player_id) ? position[lvl.player_id].x : 0.0f;

    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || entity_tag[id] != EntityTag::Enemy) continue;

        switch (enemy_behavior[id]) {
        case EnemyBehavior::WalkLeft:
            position[id].x += velocity[id].dx;
            if (position[id].x < map_left) {
                // Reached left wall — take a hit on the player
                entity_tag[id] = EntityTag::None;
                destroy_entity(id);
                lvl.enemies_killed++;
                if (entity_alive(lvl.player_id) && has_health[lvl.player_id]
                    && lvl.invincibility_timer == 0)
                {
                    health[lvl.player_id].hp--;
                    lvl.invincibility_timer = Level1State::INVINCIBILITY_FRAMES;
                    if (health[lvl.player_id].hp <= 0) {
                        lvl.game_state = GameState::PlayerDead;
                        return false;
                    }
                }
            }
            break;

        case EnemyBehavior::Patrol: {
            position[id].x += velocity[id].dx;
            float mn = patrol_min_x[id];
            float mx_p = patrol_max_x[id];
            if (position[id].x <= mn) {
                position[id].x = mn;
                velocity[id].dx = std::fabs(velocity[id].dx);  // reverse → right
            } else if (position[id].x >= mx_p) {
                position[id].x = mx_p;
                velocity[id].dx = -std::fabs(velocity[id].dx); // reverse → left
            }
            break;
        }

        case EnemyBehavior::Chase:
            // Track the player's X, staying at current Y (floor).
            if (position[id].x > px + 0.5f)
                position[id].x -= std::fabs(velocity[id].dx);
            else if (position[id].x < px - 0.5f)
                position[id].x += std::fabs(velocity[id].dx);
            // Remove if it somehow crosses the left wall
            if (position[id].x < map_left) {
                entity_tag[id] = EntityTag::None;
                destroy_entity(id);
                lvl.enemies_killed++;
            }
            break;
        }
    }

    // ── Bullet × Enemy collision ──────────────────────────────────────────────
    for (uint32_t bid = 0; bid < MAX_ENTITIES; bid++) {
        if (!entity_alive(bid) || entity_tag[bid] != EntityTag::Bullet) continue;
        for (uint32_t eid = 0; eid < MAX_ENTITIES; eid++) {
            if (!entity_alive(eid) || entity_tag[eid] != EntityTag::Enemy) continue;
            float dx = std::fabs(position[bid].x - position[eid].x);
            float dy = std::fabs(position[bid].y - position[eid].y);
            if (dx < 1.5f && dy < 1.5f) {
                entity_tag[bid] = EntityTag::None;
                destroy_entity(bid);
                health[eid].hp--;
                if (health[eid].hp <= 0) {
                    entity_tag[eid] = EntityTag::None;
                    destroy_entity(eid);
                    lvl.enemies_killed++;
                }
                break;
            }
        }
    }

    // ── Enemy × Player contact (with invincibility frames) ───────────────────
    if (entity_alive(lvl.player_id) && lvl.invincibility_timer == 0) {
        float player_x = position[lvl.player_id].x;
        float player_y = position[lvl.player_id].y;
        for (uint32_t eid = 0; eid < MAX_ENTITIES; eid++) {
            if (!entity_alive(eid) || entity_tag[eid] != EntityTag::Enemy) continue;
            float dx = std::fabs(position[eid].x - player_x);
            float dy = std::fabs(position[eid].y - player_y);
            if (dx < 1.8f && dy < 1.8f) {
                entity_tag[eid] = EntityTag::None;
                destroy_entity(eid);
                lvl.enemies_killed++;
                if (has_health[lvl.player_id]) {
                    health[lvl.player_id].hp--;
                    lvl.invincibility_timer = Level1State::INVINCIBILITY_FRAMES;
                    if (health[lvl.player_id].hp <= 0) {
                        lvl.game_state = GameState::PlayerDead;
                        return false;
                    }
                }
                break;
            }
        }
    }
    if (lvl.invincibility_timer > 0) lvl.invincibility_timer--;

    // ── Win check ─────────────────────────────────────────────────────────────
    if (lvl.enemies_killed >= Level1State::TOTAL_ENEMIES) {
        lvl.game_state = GameState::LevelComplete;
        return false;
    }

    return true;
}

std::string level1_status(const Level1State& lvl) {
    if (lvl.game_state == GameState::PlayerDead)
        return " *** GAME OVER — An enemy broke through! Press Q to quit. ***";
    if (lvl.game_state == GameState::LevelComplete)
        return " *** LEVEL 1 COMPLETE! All enemies eliminated! Press Q to quit. ***";
    return "";
}
