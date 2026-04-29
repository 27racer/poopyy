cmake_minimum_required(VERSION 3.14)
project(Group136 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- FTXUI (downloaded automatically at configure time) ----------
include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        v5.0.0
)
FetchContent_MakeAvailable(ftxui)
# ------------------------------------------------------------------------

# ── Game executable ───────────────────────────────────────────────────────
set(GAME_SOURCES
    gameloop.cpp
    resources/player_entity/src/player_entity_creator.cpp
    resource_manager/current_state.cpp
    systems/movement.cpp
    systems/render.cpp
    map_assets/map.cpp
    Menu/src/ui_constants.cpp
)

add_executable(game ${GAME_SOURCES})

target_include_directories(game PRIVATE
    resources/player_entity/include
    resource_manager
    systems
    map_assets
    Menu/src
)

target_link_libraries(game PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)

# ── Menu executable ───────────────────────────────────────────────────────
set(MENU_SOURCES
    Menu/src/main.cpp
    Menu/src/ui_constants.cpp
)

add_executable(ultrabill ${MENU_SOURCES})

target_include_directories(ultrabill PRIVATE
    Menu/src
)

target_link_libraries(ultrabill PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

target_compile_options(ultrabill PRIVATE -Wall -Wextra -Wpedantic)
