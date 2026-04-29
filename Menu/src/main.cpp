

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <string>

#include "ui_constants.hpp"

using namespace ftxui;

// ─── Animation State ───────────────────────────────────────────────────────
struct AnimState {
  int tick = 0;
  int scanline = 0;
  bool blink = true;
};

int run_menu() {
  auto screen = ScreenInteractive::TerminalOutput();

  // ─── Menu ────────────────────────────────────────────────────────────────
  const std::vector<std::string> kMenuLabels = {
    "  [ NEW GAME ]  ",
    "  [ CONTINUE ]  ",
    "  [  LEVELS  ]  ",
    "  [ SETTINGS ]  ",
    "  [   QUIT   ]  ",
  };

  const std::vector<std::string> kMenuSubs = {
    "Press ENTER to start Level 1",
    "Press ENTER to continue from Level 1",
    "Press ENTER to play Level 1 – Warrens",
    "Audio / Video / Controls",
    "Return to OS",
  };

  // ─── Panel Data ──────────────────────────────────────────────────────────
  const std::vector<std::vector<std::string>> kPanelLines = {
    {
      "NEW GAME",
      ">> ENTER to launch Level 1 <<",
      "Traverse the Warrens",
      "Defeat 10 enemies",
      "Survive to win"
    },
    {
      "CONTINUE",
      ">> ENTER to resume Level 1 <<",
      "Progress auto-saved",
      "Good luck..."
    },
    {
      "LEVELS",
      ">> ENTER to play Level 1 <<",
      "Stage 1 - Warrens  [PLAYABLE]",
      "Stage 2 - Foundry  [LOCKED]",
      "Stage 3 - Boss     [LOCKED]"
    },
    {
      "SETTINGS",
      "Volume: 80%",
      "Fullscreen: ON",
      "Controls: WASD",
      "Difficulty: Normal"
    },
    {
      "QUIT",
      "Press ENTER again to exit",
      ""
    }
  };

  int selected = 0;
  AnimState anim;

  // ─── Renderer ────────────────────────────────────────────────────────────
  auto renderer = Renderer([&] {
    int W = std::max(20, screen.dimx());
    int safe_width = std::max(1, W / 3);

    // ─── Title ─────────────────────────────────────
    Elements titleLines;
    for (size_t i = 0; i < kTitle.size(); ++i) {
      Color c = (i < 2) ? kOrange : (i < 5) ? kGold : kRed;
      titleLines.push_back(
        text(kTitle[i]) | color(c) | bold | hcenter
      );
    }

    // ─── Tagline ───────────────────────────────────
    std::string cursor = anim.blink ? "_" : " ";
    auto tagline = hbox({
      filler(),
      text("A PLATFORMER OF BLOOD, KEYS & FURY ") | color(kDim),
      text(cursor) | color(kGold),
      filler(),
    });

    // ─── Rule ──────────────────────────────────────
    auto Rule = [&](Color c) {
      return text(RepeatChar("─", std::max(0, W - 4))) | color(c);
    };

    // ─── Menu ──────────────────────────────────────
    Elements menuItems;
    for (int i = 0; i < (int)kMenuLabels.size(); ++i) {
      bool active = i == selected;

      Element label = hbox({
        text(active ? "▶ " : "  "),
        text(kMenuLabels[i]) |
          color(active ? kWhite : kGray) |
          (active ? bold : nothing),
      });

      if (active) {
        menuItems.push_back(vbox({
          label | hcenter,
          text(kMenuSubs[i]) | color(kDim) | hcenter,
        }));
      } else {
        menuItems.push_back(label | hcenter);
      }
      menuItems.push_back(text(""));
    }

    // ─── Dynamic Panel ─────────────────────────────
    const auto& panel = kPanelLines[selected];
    Elements panelUI;

    // Title
    panelUI.push_back(
      hbox({
        text("╔═ "),
        text(panel[0]) | bold | color(kGold),
        text(" ═╗")
      })
    );

    // Content
    for (size_t i = 1; i < panel.size(); ++i) {
      panelUI.push_back(
        hbox({
          text("║ "),
          text(panel[i]) | color(kWhite),
          filler(),
          text(" ║")
        })
      );
    }

    // Bottom border
    panelUI.push_back(
      hbox({
        text("╚"),
        text(RepeatChar("═", 28)),
        text("╝")
      }) | color(kGold)
    );

    // ─── Scanline ──────────────────────────────────
    auto scanBar = hbox({
      filler(),
      text(RepeatChar("▓", (anim.scanline % safe_width) + 1))
        | color(Color::RGB(30,15,5)),
      filler(),
    });

    // ─── Layout ────────────────────────────────────
    auto body = hbox({
      vbox(menuItems) | flex,
      separator(),
      vbox(panelUI) | border,
    });

    return vbox({
      vbox(titleLines),
      tagline,
      Rule(kOrange),
      body,
      Rule(kDim),
      scanBar,
    }) | border | bgcolor(kBgDark);
  });

  // ─── Input Handling ──────────────────────────────
  auto component = CatchEvent(renderer, [&](Event e) {
    if (e == Event::ArrowUp || e == Event::Character('w')) {
      selected = (selected - 1 + kMenuLabels.size()) % kMenuLabels.size();
      return true;
    }
    if (e == Event::ArrowDown || e == Event::Character('s')) {
      selected = (selected + 1) % kMenuLabels.size();
      return true;
    }
    if (e == Event::Return) {
      screen.Exit();
      return true;
    }
    if (e == Event::Character('q')) {
      selected = 4;  // QUIT
      screen.Exit();
      return true;
    }
    return false;
  });

  // ─── Animation Thread ────────────────────────────
  std::atomic<bool> running{true};
  std::thread t([&] {
    while (running) {
      std::this_thread::sleep_for(std::chrono::milliseconds(120));
      anim.tick++;
      anim.scanline = anim.tick;
      anim.blink = (anim.tick % 8) < 4;
      screen.PostEvent(Event::Custom);
    }
  });

  screen.Loop(component);

  running = false;
  t.join();

  return selected;
}
