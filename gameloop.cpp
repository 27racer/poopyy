#include "player_entity_creator.h"
#include "movement.h"
#include "render.h"
#include "map.h"
#include "ui_constants.hpp"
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

int main() {
    create_list();

    auto sz = Terminal::Size();
    uint32_t map_box = create_map(2, 1, sz.dimx - 4, sz.dimy - 3);

    uint32_t player = create_entity();
    add_position(player, 10.0f, 5.0f);
    add_velocity(player, 0.0f, 0.0f);
    add_bounding(player, 1, 2, false);
    add_health(player, 100);

    std::atomic<Movement> input_dir{Movement::Idle};
    std::atomic<bool>     input_jump{false};
    std::atomic<bool>     input_dash{false};
    std::atomic<bool>     running{true};
    std::atomic<int>      hud_dash_cd{0};

    auto screen = ScreenInteractive::Fullscreen();

    // Game update thread: ~60 fps physics tick
    std::thread game_thread([&] {
        int dash_cooldown = 0;
        int dash_frames   = 0;
        Movement last_dir    = Movement::Idle;
        bool     in_repeat   = false;
        auto     last_key_time = std::chrono::steady_clock::now();
        while (running) {
            {
                std::lock_guard<std::mutex> lock(entity_mutex);

                // Consume all inputs independently — direction, jump, dash
                Movement dir   = input_dir.exchange(Movement::Idle);
                bool     jump  = input_jump.exchange(false);
                bool     dash  = input_dash.exchange(false);

                // Key-hold inference for Left/Right (terminals don't send key-up)
                auto now = std::chrono::steady_clock::now();
                if (dir == Movement::Left || dir == Movement::Right) {
                    if (dir == last_dir) in_repeat = true;
                    else                 in_repeat = false;
                    last_key_time = now;
                    last_dir      = dir;
                } else {
                    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_key_time).count();
                    long window = in_repeat ? 60L : 500L;
                    if (ms < window) dir = last_dir;
                    else { last_dir = Movement::Idle; in_repeat = false; }
                }

                if (dash_cooldown > 0) dash_cooldown--;
                if (dash_frames  > 0) dash_frames--;
                hud_dash_cd.store(dash_cooldown);

                // Dash — one-shot, independent of direction
                if (dash && dash_cooldown == 0) {
                    velocity[player].dx = velocity_x(velocity[player].dx, Movement::Dash, /*limit=*/0.5f);
                    dash_cooldown = 45;
                    dash_frames   = 10;
                }

                // Keep dash velocity alive for its full duration
                if (dash_frames > 0) {
                    velocity[player].dx = velocity_x(velocity[player].dx, Movement::Dash, /*limit=*/0.5f);
                } else {
                    velocity[player].dx = velocity_x(velocity[player].dx, dir, /*limit=*/0.5f);
                }

                // Jump and gravity are independent of horizontal direction
                Movement vert = jump ? Movement::Jump : Movement::Idle;
                velocity[player].dy = velocity_y(velocity[player].dy, vert, /*limit=*/0.8f);

                position[player].x += velocity[player].dx;
                position[player].y += velocity[player].dy;

                apply_map_collision(player);
            }
            screen.PostEvent(Event::Custom);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    });

    // Renderer: HUD bars + canvas, all using the menu colour palette
    auto renderer = Renderer([&] {
        std::lock_guard<std::mutex> lock(entity_mutex);
        auto s = Terminal::Size();

        // Shrink map boundary to leave 2 rows for HUD bars
        collider[map_box] = {2, 1, s.dimx - 4, s.dimy - 5};

        // ── HUD data ─────────────────────────────────────────────────────
        int  hp       = has_health[player] ? health[player].hp : 0;
        int  cd       = hud_dash_cd.load();
        bool ready    = (cd == 0);
        int  filled   = (hp * 10) / 100;

        std::string hp_bar;
        for (int i = 0; i < 10; ++i) hp_bar += (i < filled ? "█" : "░");

        std::string dash_text = ready ? "READY" : "CD:" + std::to_string(cd);
        std::string pos_text  = std::to_string((int)position[player].x)
                              + "," + std::to_string((int)position[player].y);

        // ── Top HUD ──────────────────────────────────────────────────────
        auto hud_top = hbox({
            text("▐ ULTRABILL ▌") | bold | color(kGold),
            text("  HP ") | color(kDim),
            text(hp_bar) | color(kRed) | bold,
            text("  │  DASH ") | color(kDim),
            text(dash_text) | color(ready ? kGold : kDim) | bold,
            filler(),
            text("POS ") | color(kDim),
            text(pos_text) | color(kWhite),
            text("  "),
        }) | bgcolor(kBgDark);

        // ── Bottom HUD ───────────────────────────────────────────────────
        auto hud_bot = hbox({
            text("  WASD") | color(kGold), text(":Move  ") | color(kDim),
            text("SPACE") | color(kGold),  text(":Jump  ") | color(kDim),
            text("E") | color(kGold),      text(":Dash  ") | color(kDim),
            text("Q") | color(kGold),      text(":Quit") | color(kDim),
            filler(),
        }) | bgcolor(kBgDark);

        // ── Horizontal rules ─────────────────────────────────────────────
        auto hrule = [&](Color c) {
            return text(RepeatChar("─", s.dimx)) | color(c);
        };

        return vbox({
            hud_top,
            hrule(kOrange),
            render_frame(s.dimx * 2, (s.dimy - 2) * 4) | flex,
            hrule(kDim),
            hud_bot,
        }) | bgcolor(kBgDark);
    });

    // Key bindings
    auto with_input = CatchEvent(renderer, [&](Event event) -> bool {
        if (event == Event::Escape || event == Event::Character('q')) {
            running = false;
            screen.ExitLoopClosure()();
            return true;
        }
        if (event == Event::ArrowLeft  || event == Event::Character('a')) { input_dir = Movement::Left;  return true; }
        if (event == Event::ArrowRight || event == Event::Character('d')) { input_dir = Movement::Right; return true; }
        if (event == Event::Character(' ') || event == Event::Character('w')) { input_jump.store(true); return true; }
        if (event == Event::Character('e')) { input_dash.store(true); return true; }
        return false;
    });

    screen.Loop(with_input);

    running = false;
    game_thread.join();
    return 0;
}
