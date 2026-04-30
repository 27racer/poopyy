#include "run_game.h"
#include "player_entity_creator.h"
#include "movement.h"
#include "render.h"
#include "map.h"
#include "platform.h"
#include "entity_tags.h"
#include "level1.h"
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/screen/terminal.hpp>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>
#include <cmath>

using namespace ftxui;

static std::mutex entity_mutex;

// Menu colour constants (match ui_constants.cpp)
static const Color kGold    = Color::RGB(255, 185, 0);
static const Color kOrange  = Color::RGB(255, 100, 20);
static const Color kRed     = Color::RGB(220, 40,  40);
static const Color kGreen   = Color::RGB(60,  200, 60);
static const Color kDim     = Color::RGB(100, 80,  40);
static const Color kBgDark  = Color::RGB(10,  6,   2);

void run_level1() {
    // Reset ECS state between runs
    std::fill(std::begin(entity_tag), std::end(entity_tag), EntityTag::None);
    create_list();

    auto sz = Terminal::Size();
    // Reserve 2 terminal rows: 1 for HUD bar (top), 1 for status bar (bottom).
    uint32_t map_box = create_map(2, 1, sz.dimx - 4, sz.dimy - 4);

    uint32_t player = create_entity();
    add_position(player, 10.0f, 5.0f);
    add_velocity(player, 0.0f, 0.0f);
    add_bounding(player, 1, 1, false);

    Level1State lvl_state;
    level1_init(lvl_state, player, map_box);

    // Separate atomics per action so multiple inputs can fire in the same tick
    std::atomic<Movement> h_input{Movement::Idle}; // Left / Right / Idle
    std::atomic<bool>     jump_input{false};
    std::atomic<bool>     dash_input{false};
    std::atomic<bool>     down_input{false};
    std::atomic<bool>     shoot_input{false};
    std::atomic<bool>     running{true};

    auto screen = ScreenInteractive::Fullscreen();

    // ── Game thread: ~60 fps physics tick ────────────────────────────────────
    std::thread game_thread([&] {
        int dash_cooldown = 0;
        Movement last_dir     = Movement::Idle;
        bool     in_repeat    = false;
        auto     last_key_time = std::chrono::steady_clock::now();

        while (running) {
            {
                std::lock_guard<std::mutex> lock(entity_mutex);

                // Read all inputs this tick
                Movement h   = h_input.exchange(Movement::Idle);
                bool jump    = jump_input.exchange(false);
                bool dash    = dash_input.exchange(false);
                bool down    = down_input.exchange(false);
                bool shoot   = shoot_input.exchange(false);

                // Key-repeat bridging for horizontal movement only
                auto now = std::chrono::steady_clock::now();
                if (h == Movement::Left || h == Movement::Right) {
                    in_repeat     = (h == last_dir);
                    last_key_time = now;
                    last_dir      = h;
                } else {
                    auto ms   = std::chrono::duration_cast<std::chrono::milliseconds>(
                                    now - last_key_time).count();
                    long win  = in_repeat ? 60L : 500L;
                    if (ms < win) h = last_dir;
                    else { last_dir = Movement::Idle; in_repeat = false; }
                }

                // Dash: multiply current move speed by a factor; fall back to
                // last-held direction if standing still.
                if (dash_cooldown > 0) dash_cooldown--;
                bool dashed = false;
                if (dash && dash_cooldown == 0) {
                    constexpr float DASH_MULT = 4.0f;
                    if (std::fabs(velocity[player].dx) > 0.01f) {
                        velocity[player].dx *= DASH_MULT;
                    } else {
                        float dir = (last_dir == Movement::Left) ? -1.0f : 1.0f;
                        velocity[player].dx = dir * 0.5f * DASH_MULT;
                    }
                    dash_cooldown = 45;
                    dashed = true;
                }

                // Horizontal velocity (skip when dashed — don't clobber boost)
                if (!dashed)
                    velocity[player].dx = velocity_x(velocity[player].dx, h, 0.5f);

                // Vertical velocity — jump and gravity are independent of horizontal
                if (jump)
                    velocity[player].dy = velocity_y(velocity[player].dy, Movement::Jump, 0.8f);
                else
                    velocity[player].dy = velocity_y(velocity[player].dy, Movement::Idle, 0.8f);

                // Fast-fall
                if (down)
                    velocity[player].dy += 0.4f;

                position[player].x += velocity[player].dx;
                position[player].y += velocity[player].dy;

                apply_map_collision(player);
                apply_platform_collision(player);

                level1_update(lvl_state, shoot);
            }
            screen.PostEvent(Event::Custom);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    });

    // ── Renderer ─────────────────────────────────────────────────────────────
    auto renderer = Renderer([&] {
        std::lock_guard<std::mutex> lock(entity_mutex);
        auto s = Terminal::Size();
        // Keep 1 row for HUD + 1 row for status bar.
        collider[map_box] = {2, 1, s.dimx - 4, s.dimy - 4};

        // ── HUD bar ──────────────────────────────────────────────────────────
        int hp = (entity_alive(player) && has_health[player]) ? health[player].hp : 0;
        std::string hp_str;
        for (int i = 0; i < 3; i++) hp_str += (i < hp ? "♥ " : "♡ ");

        auto hud = hbox({
            text(" LEVEL 1 · WARRENS ") | bold | color(kOrange),
            text("HP: " + hp_str)       | bold | color(kRed),
            text("  Kills: " + std::to_string(lvl_state.enemies_killed)
                 + "/" + std::to_string(Level1State::TOTAL_ENEMIES))
                | bold | color(kGold),
            text("  [A/D] Move  [W/↑] Jump  [S/↓] Fall  [F] Shoot  [E] Dash  [Q] Quit")
                | color(kDim),
            filler(),
        }) | bgcolor(kBgDark);

        // ── Game canvas ──────────────────────────────────────────────────────
        auto game_canvas = render_frame(s.dimx * 2, (s.dimy - 2) * 4);

        // ── Status bar ───────────────────────────────────────────────────────
        std::string status_str = level1_status(lvl_state);
        Element status_elem;
        if (lvl_state.game_state == GameState::PlayerDead)
            status_elem = text(status_str) | bold | center | color(kRed)   | bgcolor(kBgDark);
        else if (lvl_state.game_state == GameState::LevelComplete)
            status_elem = text(status_str) | bold | center | color(kGreen) | bgcolor(kBgDark);
        else
            status_elem = text(" ") | bgcolor(kBgDark);

        return vbox({
            hud,
            game_canvas | flex,
            status_elem,
        }) | bgcolor(kBgDark);
    });

    // ── Key bindings ─────────────────────────────────────────────────────────
    auto with_input = CatchEvent(renderer, [&](Event event) -> bool {
        if (event == Event::Escape || event == Event::Character('q')) {
            running = false;
            screen.ExitLoopClosure()();
            return true;
        }
        if (event == Event::ArrowLeft  || event == Event::Character('a'))
            { h_input = Movement::Left;  return true; }
        if (event == Event::ArrowRight || event == Event::Character('d'))
            { h_input = Movement::Right; return true; }
        if (event == Event::ArrowUp    || event == Event::Character(' ')
            || event == Event::Character('w'))
            { jump_input = true;         return true; }
        if (event == Event::ArrowDown  || event == Event::Character('s'))
            { down_input = true;         return true; }
        if (event == Event::Character('e'))
            { dash_input = true;         return true; }
        if (event == Event::Character('f'))
            { shoot_input = true;        return true; }
        return false;
    });

    screen.Loop(with_input);

    running = false;
    game_thread.join();
}
