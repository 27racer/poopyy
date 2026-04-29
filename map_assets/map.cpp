//currently this is just a coordinate system
#include "map.h"
#include "entity_tags.h"
#include "player_entity_creator.h"
#include <algorithm>

uint32_t create_map(int x, int y, int w, int h) {
    uint32_t id = create_entity();
    add_position(id, x, y);
    add_collider(id, x, y, w, h);
    return id;
}

void apply_map_collision(uint32_t id) {
    if (!entity_alive(id) || !has_position[id]) return;

    int ew = (has_bounding[id]) ? bounding[id].size_x : 1;
    int eh = (has_bounding[id]) ? bounding[id].size_y : 1;

    for (uint32_t other = 0; other < MAX_ENTITIES; other++) {
        if (!entity_alive(other) || !has_collider[other]) continue;
        if (entity_tag[other] == EntityTag::Platform) continue; // handled by apply_platform_collision
        const Collider& c = collider[other];

        position[id].x = std::max((float)c.x,
                                  std::min((float)(c.x + c.w - ew), position[id].x));

        float floor = (float)(c.y + c.h - eh);
        if (position[id].y >= floor) {
            position[id].y = floor;
            if (has_velocity[id]) velocity[id].dy = 0.0f;  // landed
        } else {
            position[id].y = std::max(position[id].y, (float)c.y);
        }
    }
}
