#include "player_entity_creator.h"
#include <cstring>

static_assert(MAX_ENTITIES > 0,            "MAX_ENTITIES must be greater than zero");
static_assert(MAX_ENTITIES < UINT32_MAX,   "MAX_ENTITIES must be less than INVALID_ID");
static_assert(INVALID_ID == UINT32_MAX,    "INVALID_ID sentinel must be UINT32_MAX");

// --- Component pools (definitions) ---
Position position[MAX_ENTITIES];
Velocity velocity[MAX_ENTITIES];
Health   health  [MAX_ENTITIES];
Bounding bounding[MAX_ENTITIES];
Weapon   weapon  [MAX_ENTITIES];

bool has_position[MAX_ENTITIES];
bool has_velocity[MAX_ENTITIES];
bool has_health  [MAX_ENTITIES];
bool has_bounding[MAX_ENTITIES];
bool has_weapon  [MAX_ENTITIES];

// --- Internal bookkeeping ---
static bool   alive    [MAX_ENTITIES] = {};
static uint32_t free_list[MAX_ENTITIES];
static uint32_t free_head = 0;         // next index to pop from free_list
static uint32_t free_count = MAX_ENTITIES;

// Run once on first use: fill the free list with every slot in order.
static void init_free_list() {
    static bool initialised = false;
    if (initialised) return;
    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
        free_list[i] = i;
    initialised = true;
}

// --- Entity lifecycle ---

uint32_t create_entity() {
    init_free_list();

    if (free_count == 0)
        return INVALID_ID;

    uint32_t id = free_list[free_head % MAX_ENTITIES];
    ++free_head;
    --free_count;

    alive[id] = true;
    return id;
}

void destroy_entity(uint32_t id) {
    static_assert(MAX_ENTITIES <= UINT32_MAX, "MAX_ENTITIES overflows uint32_t");
    if (id >= MAX_ENTITIES || !alive[id]) return;

    // Clear all component flags (data can stay; the flag gates access).
    has_position[id] = false;
    has_velocity[id] = false;
    has_health  [id] = false;
    has_bounding[id] = false;
    has_weapon  [id] = false;

    alive[id] = false;

    // Return the slot to the free list.
    free_list[(free_head + free_count) % MAX_ENTITIES] = id;
    ++free_count;
}

bool entity_alive(uint32_t id) {
    if (id >= MAX_ENTITIES) return false;
    return alive[id];
}