cmake_minimum_required(VERSION 3.14)
project(ultrabill LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v6.1.9
)

FetchContent_MakeAvailable(ftxui)

# ✅ Make sure ALL source files are listed
add_executable(ultrabill
  src/main.cpp
  src/ui_constants.cpp
)

target_link_libraries(ultrabill PRIVATE
  ftxui::component
  ftxui::dom
  ftxui::screen
)