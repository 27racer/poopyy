#pragma once
#include <cstdint>

// Creates a map-boundary entity with a Collider defining the playfield box.
// x, y = top-left corner; w, h = dimensions (all in game/terminal units).
// Returns the entity ID so the caller can reference it later.
uint32_t create_map(int x, int y, int w, int h);

// Pushes entity `id` back inside every Collider box in the world.
// Also resets vertical velocity when the entity lands on the floor.
void apply_map_collision(uint32_t id);
