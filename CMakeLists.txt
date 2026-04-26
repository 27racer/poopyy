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
    back_end/player_entity/src/player_entity_creator.cpp
    resource_manager/current_state.cpp
    systems/movement.cpp
)

add_executable(game ${SOURCES})

target_include_directories(game PRIVATE
    back_end/player_entity/include
    resource_manager
    systems
)

target_link_libraries(game PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
