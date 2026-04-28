/*
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

using namespace ftxui;

// ─── Colours ───────────────────────────────────────────────────────────────
static const Color kGold   = Color::RGB(255,185,0);
static const Color kOrange = Color::RGB(255,100,20);
static const Color kRed    = Color::RGB(220,40,40);
static const Color kDim    = Color::RGB(100,80,40);
static const Color kWhite  = Color::RGB(240,230,200);
static const Color kGray   = Color::RGB(120,110,90);
static const Color kBgDark = Color::RGB(10,6,2);

// ─── ASCII Title ───────────────────────────────────────────────────────────
static const std::vector<std::string> kTitle = {
"██╗   ██╗██╗     ████████╗██████╗  █████╗ ██████╗ ██╗   ██╗     ██╗     ",
"██║   ██║██║     ╚══██╔══╝██╔══██╗██╔══██╗██╔══██╗██║.  ██║     ██║     ",
"██║   ██║██║        ██║   ██████╔╝███████║██████╔╝██║.  ██║     ██║     ",
"██║   ██║██║        ██║   ██╔══██╗██╔══██║██╔══██╗██║.  ██║     ██║     ",
"╚██████╔╝███████╗   ██║   ██║  ██║██║  ██║██████╔╝██║   ███████╗███████╗",
" ╚═════╝ ╚══════╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝ ╚═╝   ╚══════╝╚══════╝"
};

// ─── Safe repeat ───────────────────────────────────────────────────────────
static std::string RepeatChar(const std::string& ch, int n) {
  if (n <= 0) return "";
  std::string out;
  for (int i = 0; i < n; ++i) out += ch;
  return out;
}

// ─── Animation state ───────────────────────────────────────────────────────
struct AnimState {
  int tick = 0;
  int scanline = 0;
  bool blink = true;
};

int main() {
  auto screen = ScreenInteractive::TerminalOutput(); // safer

  const std::vector<std::string> kMenuLabels = {
    "  [ NEW GAME ]  ",
    "  [ CONTINUE ]  ",
    "  [  LEVELS  ]  ",
    "  [ SETTINGS ]  ",
    "  [   QUIT   ]  ",
  };

  const std::vector<std::string> kMenuSubs = {
    "Begin your hunt for the two keys",
    "Resume your last session",
    "Level 1 · Level 2 · Boss Fight",
    "Audio / Video / Controls",
    "Return to OS",
  };

  const std::vector<std::vector<std::string>> kPanelLines = {
    { "OBJECTIVE",
      "Traverse Level 1 & Level 2.",
      "Defeat enemies to collect Keys.",
      "With 2 Keys, unlock the BOSS door.",
      "Destroy the final guardian to win." },
    { "SAVED PROGRESS",
      "Level 1  ▸  Complete  [KEY ✓]",
      "Level 2  ▸  In progress...",
      "Keys collected :  1 / 2",
      "Boss door :  LOCKED" },
    { "LEVEL SELECT",
      "Stage 1 — THE WARRENS",
      "Stage 2 — IRON FOUNDRY",
      "Stage 3 — BOSS : ??? (locked)",
      "Unlock boss by finding 2 keys." },
    { "SETTINGS",
      "Volume [========--] 80%",
      "Fullscreen [ON]",
      "Key bindings : WASD",
      "Difficulty : NORMAL" },
    { "QUIT",
      "",
      "Are you sure?",
      "Press ENTER again to confirm.",
      "" },
  };

  int selected = 0;
  AnimState anim;

  auto KeyIcon = [](bool collected) -> Element {
    return collected
      ? text(" [KEY]") | color(kGold) | bold
      : text(" [---]") | color(kGray);
  };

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

    // ─── Panel ─────────────────────────────────────
    const auto& panel = kPanelLines[selected];
    Elements panelUI;

    panelUI.push_back(
      hbox({
        text("╔═ "),
        text(panel[0]),
        text(" ═╗"),
      }) | color(kGold) | bold
    );

    for (size_t i = 1; i < panel.size(); ++i) {
      panelUI.push_back(
        hbox({
          text("║ "),
          text(panel[i]) | color(kWhite),
          filler(),
          text(" ║") | color(kGold),
        })
      );
    }

    panelUI.push_back(
      hbox({
        text("╚"),
        text(RepeatChar("═", 28)),
        text("╝"),
      }) | color(kGold)
    );

    // ─── Key row ───────────────────────────────────
    auto keyRow = hbox({
      filler(),
      text("KEYS: ") | color(kGray),
      KeyIcon(true),
      text(" "),
      KeyIcon(false),
      text("  boss door: ") | color(kGray),
      text("LOCKED") | color(kRed) | bold,
      filler(),
    });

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
      keyRow,
      Rule(kDim),
      body,
      Rule(kDim),
      scanBar,
    }) | border | bgcolor(kBgDark);
  });

  auto component = CatchEvent(renderer, [&](Event e) {
    if (e == Event::ArrowUp || e == Event::Character('w')) {
      selected = (selected - 1 + kMenuLabels.size()) % kMenuLabels.size();
      return true;
    }
    if (e == Event::ArrowDown || e == Event::Character('s')) {
      selected = (selected + 1) % kMenuLabels.size();
      return true;
    }
    if (e == Event::Return && selected == 4) {
      screen.Exit();
      return true;
    }
    if (e == Event::Character('q')) {
      screen.Exit();
      return true;
    }
    return false;
  });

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

  return 0;
}
*/
/*
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

#include "ui_constants.hpp"

using namespace ftxui;

struct AnimState {
  int tick = 0;
  int scanline = 0;
  bool blink = true;
};

int main() {
  auto screen = ScreenInteractive::TerminalOutput();

  const std::vector<std::string> kMenuLabels = {
    "  [ NEW GAME ]  ",
    "  [ CONTINUE ]  ",
    "  [  LEVELS  ]  ",
    "  [ SETTINGS ]  ",
    "  [   QUIT   ]  ",
  };

  const std::vector<std::string> kMenuSubs = {
    "Begin your hunt for the two keys",
    "Resume your last session",
    "Level 1 · Level 2 · Boss Fight",
    "Audio / Video / Controls",
    "Return to OS",
  };

  int selected = 0;
  AnimState anim;

  auto renderer = Renderer([&] {
    int W = std::max(20, screen.dimx());
    int safe_width = std::max(1, W / 3);

    // Title
    Elements titleLines;
    for (size_t i = 0; i < kTitle.size(); ++i) {
      Color c = (i < 2) ? kOrange : (i < 5) ? kGold : kRed;
      titleLines.push_back(
        text(kTitle[i]) | color(c) | bold | hcenter
      );
    }

    // Tagline
    std::string cursor = anim.blink ? "_" : " ";
    auto tagline = hbox({
      filler(),
      text("A PLATFORMER OF BLOOD, KEYS & FURY ") | color(kDim),
      text(cursor) | color(kGold),
      filler(),
    });

    // Rule
    auto Rule = [&](Color c) {
      return text(RepeatChar("─", std::max(0, W - 4))) | color(c);
    };

    // Menu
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

    // Panel
    Elements panelUI;
    panelUI.push_back(
      hbox({ text("╔═ "), text("INFO"), text(" ═╗") }) | color(kGold)
    );
    panelUI.push_back(
      hbox({ text("║ "), text("Demo panel"), filler(), text(" ║") })
    );
    panelUI.push_back(
      hbox({ text("╚"), text(RepeatChar("═", 28)), text("╝") }) | color(kGold)
    );

    // Scanline
    auto scanBar = hbox({
      filler(),
      text(RepeatChar("▓", (anim.scanline % safe_width) + 1))
        | color(Color::RGB(30,15,5)),
      filler(),
    });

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

  auto component = CatchEvent(renderer, [&](Event e) {
    if (e == Event::ArrowUp || e == Event::Character('w')) {
      selected = (selected - 1 + kMenuLabels.size()) % kMenuLabels.size();
      return true;
    }
    if (e == Event::ArrowDown || e == Event::Character('s')) {
      selected = (selected + 1) % kMenuLabels.size();
      return true;
    }
    if (e == Event::Return && selected == 4) {
      screen.Exit();
      return true;
    }
    return false;
  });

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

  return 0;
}
*/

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

int main() {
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
    "Begin your hunt for the two keys",
    "Resume your last session",
    "Level 1 · Level 2 · Boss Fight",
    "Audio / Video / Controls",
    "Return to OS",
  };

  // ─── Panel Data ──────────────────────────────────────────────────────────
  const std::vector<std::vector<std::string>> kPanelLines = {
    {
      "OBJECTIVE",
      "Traverse Level 1 & Level 2",
      "Defeat enemies to collect keys",
      "Unlock the boss door",
      "Defeat final boss to win"
    },
    {
      "CONTINUE",
      "Resume your last saved run",
      "Progress is automatically saved",
      "Good luck..."
    },
    {
      "LEVELS",
      "Stage 1 - Warrens",
      "Stage 2 - Foundry",
      "Stage 3 - Boss (locked)"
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
    if (e == Event::Return && selected == 4) {
      screen.Exit();
      return true;
    }
    if (e == Event::Character('q')) {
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

  return 0;
}