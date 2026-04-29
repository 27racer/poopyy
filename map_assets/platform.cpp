#include "platform.h"
#include "entity_tags.h"
#include "player_entity_creator.h"

uint32_t create_platform(int x, int y, int w, int h) {
    uint32_t id = create_entity();
    add_position(id, (float)x, (float)y);
    add_collider(id, x, y, w, h);
    entity_tag[id] = EntityTag::Platform;
    return id;
}

void apply_platform_collision(uint32_t id) {
    if (!entity_alive(id) || !has_position[id] || !has_velocity[id]) return;

    float ey  = position[id].y;
    int   eh  = has_bounding[id] ? bounding[id].size_y : 1;
    int   ew  = has_bounding[id] ? bounding[id].size_x : 1;
    float dy  = velocity[id].dy;

    // Reconstruct the bottom edge position from the START of this tick
    // (position was already advanced by velocity before this function is called).
    float entity_bottom_now  = ey + eh;
    float entity_bottom_prev = entity_bottom_now - dy;

    for (uint32_t other = 0; other < MAX_ENTITIES; other++) {
        if (!entity_alive(other) || entity_tag[other] != EntityTag::Platform) continue;
        const Collider& c = collider[other];

        float plt  = (float)c.y;              // platform top (game units)
        float pll  = (float)c.x;              // platform left
        float plr  = (float)(c.x + c.w);      // platform right

        // Horizontal overlap required (with a small inset tolerance)
        float ex = position[id].x;
        if (ex + (float)ew <= pll + 0.3f || ex >= plr - 0.3f) continue;

        // One-way: only land when falling (dy >= 0) AND the entity crossed
        // the platform surface this tick (was above it, now at or below it).
        if (dy >= 0.0f
            && entity_bottom_prev <= plt + 0.05f
            && entity_bottom_now  >= plt)
        {
            position[id].y    = plt - (float)eh;
            velocity[id].dy   = 0.0f;
        }
    }
}
