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
extern bool has_collider[MAX_ENTITIES];

//hold the values for each component
extern Position position[MAX_ENTITIES];
extern Velocity velocity[MAX_ENTITIES];
extern Health   health  [MAX_ENTITIES];
extern Bounding bounding[MAX_ENTITIES];
extern Weapon   weapon  [MAX_ENTITIES];
extern Collider collider[MAX_ENTITIES];
 
extern bool     free_list[MAX_ENTITIES];
extern uint32_t entity_count;
 
// --- Entity lifecycle ---
// Must be called once before any create_entity().
void create_list();

// Returns a new unique ID, or INVALID_ID if the pool is full.
uint32_t create_entity();

// Strips all components from an entity and returns the slot to the free list.
void destroy_entity(uint32_t id);

// True if the slot currently holds a live entity.
bool entity_alive(uint32_t id);

// --- Attach individual components after create_entity() ---
void add_position(uint32_t id, float x, float y);
void add_velocity(uint32_t id, float dx, float dy);
void add_health  (uint32_t id, int hp);
void add_bounding(uint32_t id, int size_x, int size_y, bool is_collide);
void add_weapon  (uint32_t id, const char* name, int dmg);
void add_collider(uint32_t id, int x, int y, int w, int h);
 
#endif // PLAYER_ENTITY_CREATOR_H
 