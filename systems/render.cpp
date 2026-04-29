#include "render.h"
#include "player_entity_creator.h"
#include "ui_constants.hpp"
#include <ftxui/dom/canvas.hpp>

using namespace ftxui;

Element render_frame(int canvas_w, int canvas_h) {
    auto c = Canvas(canvas_w, canvas_h);

    // Draw collider box outlines in dim orange
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_collider[id]) continue;
        const Collider& col = collider[id];
        int x1 = col.x * 2,             y1 = col.y * 4;
        int x2 = (col.x + col.w) * 2,   y2 = (col.y + col.h) * 4;

        for (int x = x1 + 2; x < x2; x += 2) {
            c.DrawText(x, y1, "─", kOrange);
            c.DrawText(x, y2, "─", kOrange);
        }
        for (int y = y1 + 4; y < y2; y += 4) {
            c.DrawText(x1, y, "│", kOrange);
            c.DrawText(x2, y, "│", kOrange);
        }
        c.DrawText(x1, y1, "╔", kOrange);
        c.DrawText(x2, y1, "╗", kOrange);
        c.DrawText(x1, y2, "╚", kOrange);
        c.DrawText(x2, y2, "╝", kOrange);
    }

    // Draw player entities: 1 col wide × 2 rows tall, gold
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_position[id] || has_collider[id]) continue;
        int px = (int)position[id].x * 2;
        int py = (int)position[id].y * 4;
        c.DrawText(px, py,     "█", kGold);
        c.DrawText(px, py + 4, "█", kGold);
    }

    return canvas(std::move(c));
}
