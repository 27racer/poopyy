#include "render.h"
#include "player_entity_creator.h"
#include "entity_tags.h"
#include <ftxui/dom/canvas.hpp>

using namespace ftxui;

// ── Color palette (mirrors Menu/src/ui_constants.cpp) ───────────────────────
static const Color kGold    = Color::RGB(255, 185, 0);
static const Color kOrange  = Color::RGB(255, 100, 20);
static const Color kRed     = Color::RGB(220, 40,  40);
static const Color kBossRed = Color::RGB(255, 60,  60);
static const Color kDimGold = Color::RGB(80,  60,  25);
static const Color kBgDark  = Color::RGB(10,  6,   2);
static const Color kBullet  = Color::RGB(255, 200, 50);

// Helper: build a style lambda from a color + bold flag
#define STYLE(col, b) ([](Pixel& p){ p.foreground_color = (col); p.bold = (b); p.background_color = kBgDark; })

Element render_frame(int canvas_w, int canvas_h) {
    auto c = Canvas(canvas_w, canvas_h);

    // ── Draw all collider entities ────────────────────────────────────────────
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_collider[id]) continue;
        const Collider& col = collider[id];
        int x1 = col.x * 2,           y1 = col.y * 4;
        int x2 = (col.x + col.w) * 2, y2 = (col.y + col.h) * 4;

        if (entity_tag[id] == EntityTag::Platform) {
            // Filled platform using block characters, dim-gold coloured
            for (int cx = x1; cx <= x2; cx += 2)
                c.DrawText(cx, y1, "▓", STYLE(kDimGold, false));
            // Add a slightly brighter top edge
            for (int cx = x1; cx <= x2; cx += 2)
                c.DrawText(cx, y1, "▓", STYLE(Color::RGB(120, 95, 40), false));
        } else {
            // Map boundary – double-line box, orange-themed
            auto border = STYLE(kOrange, true);
            for (int x = x1 + 2; x < x2; x += 2) {
                c.DrawText(x, y1, "═", border);
                c.DrawText(x, y2, "═", border);
            }
            for (int y = y1 + 4; y < y2; y += 4) {
                c.DrawText(x1, y, "║", border);
                c.DrawText(x2, y, "║", border);
            }
            c.DrawText(x1, y1, "╔", border);
            c.DrawText(x2, y1, "╗", border);
            c.DrawText(x1, y2, "╚", border);
            c.DrawText(x2, y2, "╝", border);
        }
    }

    // ── Draw mobile entities (no collider) ────────────────────────────────────
    for (uint32_t id = 0; id < MAX_ENTITIES; id++) {
        if (!entity_alive(id) || !has_position[id] || has_collider[id]) continue;

        int cx = (int)position[id].x * 2;
        int cy = (int)position[id].y * 4;

        switch (entity_tag[id]) {

        case EntityTag::Player: {
            // Persist the last non-zero horizontal direction across idle frames.
            static bool s_facing_right = true;
            if (has_velocity[id] && velocity[id].dx >  0.01f) s_facing_right = true;
            if (has_velocity[id] && velocity[id].dx < -0.01f) s_facing_right = false;

            // Head — diamond to distinguish from round bullets
            if (cy >= 4)
                c.DrawText(cx, cy - 4, "♦", STYLE(kGold, true));
            // Body: gun faces the direction of movement
            c.DrawText(cx, cy, s_facing_right ? "[►" : "◄]", STYLE(kGold, true));
            break;
        }

        case EntityTag::Enemy: {
            bool is_boss      = has_health[id] && health[id].hp > 1;
            bool facing_right = has_velocity[id] && velocity[id].dx > 0.0f;

            if (is_boss) {
                if (cy >= 4)
                    c.DrawText(cx, cy - 4, "◆", STYLE(kBossRed, true));
                c.DrawText(cx, cy, facing_right ? "[☠" : "☠]", STYLE(kBossRed, true));
            } else {
                if (cy >= 4)
                    c.DrawText(cx, cy - 4, "●", STYLE(kRed, true));
                c.DrawText(cx, cy, facing_right ? "[►" : "◄]", STYLE(kRed, true));
            }
            break;
        }

        case EntityTag::Bullet:
            c.DrawText(cx, cy, "●", STYLE(kBullet, true));
            break;

        default:
            c.DrawText(cx, cy, "@", STYLE(kGold, false));
            break;
        }
    }

    return canvas(std::move(c)) | bgcolor(kBgDark);
}
