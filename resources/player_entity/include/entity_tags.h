#pragma once
#include <cstdint>
#include "player_entity_creator.h"

// Identifies the logical role of each entity so render and game systems
// can treat players, enemies, and bullets differently without extra components.
enum class EntityTag : uint8_t {
    None     = 0,
    Player   = 1,
    Enemy    = 2,
    Bullet   = 3,
    Map      = 4,
    Platform = 5   // solid one-way platform; handled separately from map boundary
};

extern EntityTag entity_tag[MAX_ENTITIES];
