//uses components to build entities, these entities are stored in a array and sent to other functions that may require it
#ifndef PLAYER_ENTITY_CREATOR_H
#define PLAYER_ENTITY_CREATOR_H
#include "components.h"
#include <cstdint>

constexpr uint32_t MAX_ENTITIES = MAX_PLAYER_ENTITIES;
constexpr uint32_t INVALID_ID   = UINT32_MAX;
 
//does the entity have a component?

extern bool has_position[MAX_ENTITIES];
extern bool has_velocity[MAX_ENTITIES];
extern bool has_health  [MAX_ENTITIES];
extern bool has_bounding[MAX_ENTITIES];
extern bool has_weapon  [MAX_ENTITIES];

//hold the values for each component
extern Position position[MAX_ENTITIES];
extern Velocity velocity[MAX_ENTITIES];
extern Health   health  [MAX_ENTITIES];
extern Bounding bounding[MAX_ENTITIES];
extern Weapon   weapon  [MAX_ENTITIES];
 
uint32_t free_list[MAX_ENTITIES]; 
 
// --- Entity lifecycle ---
// Returns a new unique ID, or INVALID_ID if the pool is full.
uint32_t create_entity();
 
// Strips all components from an entity and returns the slot to the free list.
void destroy_entity(uint32_t id);
 
// True if the slot currently holds a live entity.
bool entity_alive(uint32_t id);
 
#endif // PLAYER_ENTITY_CREATOR_H
 