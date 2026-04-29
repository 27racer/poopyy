#pragma once
#include <cstdint>

// Creates a one-way platform entity (solid only from above).
// x, y = top-left corner; w, h = dimensions (game / terminal units).
// Returns the entity ID.
uint32_t create_platform(int x, int y, int w, int h);

// One-way platform collision: snaps entity `id` onto the top surface of any
// Platform-tagged collider it falls through.  Must be called AFTER apply_map_collision.
void apply_platform_collision(uint32_t id);
