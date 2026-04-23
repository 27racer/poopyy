#include "player_entity_creator.h"
#include <cstring>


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

void destroy_entity(uint32_t &id) {
    free_list[id] = true;
    id = INVALID_ID;
    has_position[id] = false;
    has_velocity[id] = false;
    has_health[id] = false;
    has_bounding[id] = false;
    has_weapon[id] = false;
    entity_count--;
}

bool entity_alive(uint32_t &id) {
    return id < MAX_ENTITIES && !free_list[id];
    id = INVALID_ID;
}