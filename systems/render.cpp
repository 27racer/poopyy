#include "render.h"
#include "player_entity_creator.h"
#include <ftxui/dom/canvas.hpp>

using namespace ftxui;

Element render_frame(int canvas_w, int canvas_h) {
    auto c = Canvas(canvas_w, canvas_h);

    // Draw Collider box outlines
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_collider[id]) continue;
        const Collider& col = collider[id];
        int x1 = col.x * 2,             y1 = col.y * 4;
        int x2 = (col.x + col.w) * 2,   y2 = (col.y + col.h) * 4;

        // Horizontal edges
        for (int x = x1 + 2; x < x2; x += 2) {
            c.DrawText(x, y1, "─");
            c.DrawText(x, y2, "─");
        }
        // Vertical edges
        for (int y = y1 + 4; y < y2; y += 4) {
            c.DrawText(x1, y, "│");
            c.DrawText(x2, y, "│");
        }
        // Corners
        c.DrawText(x1, y1, "┌");
        c.DrawText(x2, y1, "┐");
        c.DrawText(x1, y2, "└");
        c.DrawText(x2, y2, "┘");
    }

    // Draw entities with a position (skip pure map/collider entities)
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_position[id] || has_collider[id]) continue;
        // Canvas coords: 2 units per terminal col, 4 units per terminal row
        c.DrawText((int)position[id].x * 2, (int)position[id].y * 4, "@");
    }

    return canvas(std::move(c));
}
