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
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>

using namespace ftxui;

static std::mutex entity_mutex;

// Menu colour constants (match ui_constants.cpp)
static const Color kGold    = Color::RGB(255, 185, 0);
static const Color kOrange  = Color::RGB(255, 100, 20);
static const Color kRed     = Color::RGB(220, 40,  40);
static const Color kGreen   = Color::RGB(60,  200, 60);
static const Color kDim     = Color::RGB(100, 80,  40);
static const Color kBgDark  = Color::RGB(10,  6,   2);

int main() {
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

    std::atomic<Movement> input{Movement::Idle};
    std::atomic<bool>     running{true};
    std::atomic<bool>     shoot_input{false};
    std::atomic<bool>     down_input{false};  // fast-fall (4th direction)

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
                Movement m = input.exchange(Movement::Idle);
                auto now = std::chrono::steady_clock::now();
                if (m == Movement::Left || m == Movement::Right) {
                    if (m == last_dir) in_repeat = true;
                    else               in_repeat = false;
                    last_key_time = now;
                    last_dir      = m;
                } else if (m == Movement::Idle) {
                    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                                  now - last_key_time).count();
                    long window = in_repeat ? 60L : 500L;
                    if (ms < window) m = last_dir;
                    else { last_dir = Movement::Idle; in_repeat = false; }
                }

                if (dash_cooldown > 0) dash_cooldown--;
                if (m == Movement::Dash && dash_cooldown == 0) {
                    velocity[player].dx = velocity_x(velocity[player].dx,
                                                     Movement::Dash, 0.5f);
                    dash_cooldown = 45;
                    m = Movement::Idle;
                }

                velocity[player].dx = velocity_x(velocity[player].dx, m, 0.5f);
                velocity[player].dy = velocity_y(velocity[player].dy, m, 0.8f);

                // Down direction: fast-fall / 4th direction
                if (down_input.exchange(false))
                    velocity[player].dy += 0.4f;

                position[player].x += velocity[player].dx;
                position[player].y += velocity[player].dy;

                apply_map_collision(player);
                apply_platform_collision(player);  // one-way platform landing

                bool shoot = shoot_input.exchange(false);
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
            { input = Movement::Left;  return true; }
        if (event == Event::ArrowRight || event == Event::Character('d'))
            { input = Movement::Right; return true; }
        if (event == Event::ArrowUp    || event == Event::Character(' ')
            || event == Event::Character('w'))
            { input = Movement::Jump;  return true; }
        if (event == Event::ArrowDown  || event == Event::Character('s'))
            { down_input = true;       return true; }
        if (event == Event::Character('e'))
            { input = Movement::Dash;  return true; }
        if (event == Event::Character('f'))
            { shoot_input = true;      return true; }
        return false;
    });

    screen.Loop(with_input);

    running = false;
    game_thread.join();
    return 0;
}
