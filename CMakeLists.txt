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

set(SOURCES
    gameloop.cpp
    resources/player_entity/src/player_entity_creator.cpp
    resources/player_entity/src/entity_tags.cpp
    resource_manager/current_state.cpp
    systems/movement.cpp
    systems/render.cpp
    map_assets/map.cpp
    map_assets/platform.cpp
    level1/level1.cpp
)

add_executable(game ${SOURCES})

target_include_directories(game PRIVATE
    resources/player_entity/include
    resource_manager
    systems
    map_assets
    level1
)

target_link_libraries(game PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
