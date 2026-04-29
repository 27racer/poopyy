#include "player_entity_creator.h"
#include <cstring>

// --- Component pools (definitions) ---
Position position[MAX_ENTITIES];
Velocity velocity[MAX_ENTITIES];
Health   health  [MAX_ENTITIES];
Bounding bounding[MAX_ENTITIES];
Weapon   weapon  [MAX_ENTITIES];
Collider collider[MAX_ENTITIES];

bool has_position[MAX_ENTITIES];
bool has_velocity[MAX_ENTITIES];
bool has_health  [MAX_ENTITIES];
bool has_bounding[MAX_ENTITIES];
bool has_weapon  [MAX_ENTITIES];
bool has_collider[MAX_ENTITIES];

//initialize the free list
bool free_list[MAX_ENTITIES];
uint32_t entity_count = 0;

void create_list(){
    for(uint32_t i = 0; i < MAX_ENTITIES; i++) {
        free_list[i] = true; //true means the slot is free
    }    
}


uint32_t create_entity() {
    for (uint32_t i = 0; i < MAX_ENTITIES; i++) {
        if (free_list[i]) {
            free_list[i] = false;
            entity_count++;
            return i;
        }
    }
    return INVALID_ID;
}

void destroy_entity(uint32_t id) {
    if (id >= MAX_ENTITIES) return;
    // clear components first, then release the slot
    has_position[id] = false;
    has_velocity[id] = false;
    has_health[id] = false;
    has_bounding[id] = false;
    has_weapon[id] = false;
    has_collider[id] = false;
    free_list[id] = true;
    entity_count--;
}

bool entity_alive(uint32_t id) {
    return id < MAX_ENTITIES && !free_list[id];
}

// --- Component adders ---
void add_position(uint32_t id, float x, float y) {
    if (id >= MAX_ENTITIES) return;
    position[id] = {x, y};
    has_position[id] = true;
}

void add_velocity(uint32_t id, float dx, float dy) {
    if (id >= MAX_ENTITIES) return;
    velocity[id] = {dx, dy};
    has_velocity[id] = true;
}

void add_health(uint32_t id, int hp) {
    if (id >= MAX_ENTITIES) return;
    health[id] = {hp};
    has_health[id] = true;
}

void add_bounding(uint32_t id, int size_x, int size_y, bool is_collide) {
    if (id >= MAX_ENTITIES) return;
    bounding[id] = {size_x, size_y, is_collide};
    has_bounding[id] = true;
}

void add_weapon(uint32_t id, const char* name, int dmg) {
    if (id >= MAX_ENTITIES) return;
    std::strncpy(weapon[id].name, name, CHAR_LIMIT - 1);
    weapon[id].name[CHAR_LIMIT - 1] = '\0';
    weapon[id].dmg = dmg;
    has_weapon[id] = true;
}

void add_collider(uint32_t id, int x, int y, int w, int h) {
    if (id >= MAX_ENTITIES) return;
    collider[id] = {x, y, w, h};
    has_collider[id] = true;
}