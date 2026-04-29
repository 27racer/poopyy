#include "player_entity_creator.h"
#include "movement.h"
#include "render.h"
#include "map.h"
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/screen/terminal.hpp>
#include <atomic>
#include <chrono>
#include <mutex>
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
    add_bounding(player, 1, 1, false);

    std::atomic<Movement> input{Movement::Idle};
    std::atomic<bool>     running{true};

    auto screen = ScreenInteractive::Fullscreen();

    // Game update thread: ~60 fps physics tick
    std::thread game_thread([&] {
        int dash_cooldown = 0;
        Movement last_dir    = Movement::Idle;
        bool     in_repeat   = false;
        auto     last_key_time = std::chrono::steady_clock::now();
        while (running) {
            {
                std::lock_guard<std::mutex> lock(entity_mutex);
                Movement m = input.exchange(Movement::Idle);
                auto now = std::chrono::steady_clock::now();
                if (m == Movement::Left || m == Movement::Right) {
                    // same direction arriving again = OS key-repeat has started
                    if (m == last_dir) in_repeat = true;
                    else               in_repeat = false;
                    last_key_time = now;
                    last_dir      = m;
                } else if (m == Movement::Idle) {
                    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_key_time).count();
                    // Short window once repeats are flowing (30ms rate → 60ms safe bridge).
                    // Long window for the initial press before the first repeat arrives (~375ms on macOS).
                    long window = in_repeat ? 60L : 500L;
                    if (ms < window) m = last_dir;
                    else { last_dir = Movement::Idle; in_repeat = false; }
                }

                if (dash_cooldown > 0) dash_cooldown--;

                // Dash is gated by cooldown; consumed separately so gravity still applies
                if (m == Movement::Dash && dash_cooldown == 0) {
                    velocity[player].dx = velocity_x(velocity[player].dx, Movement::Dash, /*limit=*/0.5f);
                    dash_cooldown = 45;
                    m = Movement::Idle;
                }

                velocity[player].dx = velocity_x(velocity[player].dx, m, /*limit=*/0.5f);
                velocity[player].dy = velocity_y(velocity[player].dy, m, /*limit=*/0.8f);

                position[player].x += velocity[player].dx;
                position[player].y += velocity[player].dy;

                apply_map_collision(player);
            }
            screen.PostEvent(Event::Custom);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    });

    // Renderer: updates map bounds to match the live terminal size, then draws
    auto renderer = Renderer([&] {
        std::lock_guard<std::mutex> lock(entity_mutex);
        auto s = Terminal::Size();
        collider[map_box] = {2, 1, s.dimx - 4, s.dimy - 3};
        return render_frame(s.dimx * 2, s.dimy * 4);
    });

    // Key bindings
    auto with_input = CatchEvent(renderer, [&](Event event) -> bool {
        if (event == Event::Escape || event == Event::Character('q')) {
            running = false;
            screen.ExitLoopClosure()();
            return true;
        }
        if (event == Event::ArrowLeft  || event == Event::Character('a')) { input = Movement::Left;  return true; }
        if (event == Event::ArrowRight || event == Event::Character('d')) { input = Movement::Right; return true; }
        if (event == Event::Character(' ') || event == Event::Character('w')) { input = Movement::Jump; return true; }
        if (event == Event::Character('e')) { input = Movement::Dash; return true; }
        return false;
    });

    screen.Loop(with_input);

    running = false;
    game_thread.join();
    return 0;
}
