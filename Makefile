CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
TARGET   := game
BUILD    := build/project

# ── project sources ───────────────────────────────────────────────────────────
GAME_SRCS := \
    main.cpp \
    gameloop.cpp \
    Menu/src/main.cpp \
    Menu/src/ui_constants.cpp \
    resources/player_entity/src/player_entity_creator.cpp \
    resources/player_entity/src/entity_tags.cpp \
    resource_manager/current_state.cpp \
    systems/movement.cpp \
    systems/render.cpp \
    map_assets/map.cpp \
    map_assets/platform.cpp \
    level1/level1.cpp

GAME_INCS := \
    -I. \
    -IMenu/src \
    -Iresources/player_entity/include \
    -Iresource_manager \
    -Isystems \
    -Imap_assets \
    -Ilevel1

# ── FTXUI ─────────────────────────────────────────────────────────────────────
FTXUI_ROOT := deps/ftxui
FTXUI_INC  := -I$(FTXUI_ROOT)/include -I$(FTXUI_ROOT)/src

# screen and dom modules are fully used (exclude test files)
FTXUI_SCREEN_SRCS := $(filter-out %_test.cpp, \
    $(wildcard $(FTXUI_ROOT)/src/ftxui/screen/*.cpp))
FTXUI_DOM_SRCS    := $(filter-out %_test.cpp, \
    $(wildcard $(FTXUI_ROOT)/src/ftxui/dom/*.cpp))

# component module – exclude UI widgets not referenced by this codebase
# (we only use: ScreenInteractive, Renderer, CatchEvent, Event, Loop, animation)
FTXUI_COMP_UNUSED := \
    $(FTXUI_ROOT)/src/ftxui/component/button.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/checkbox.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/collapsible.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/dropdown.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/hoverable.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/input.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/menu.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/modal.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/radiobox.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/resizable_split.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/slider.cpp \
    $(FTXUI_ROOT)/src/ftxui/component/window.cpp

FTXUI_COMP_SRCS := $(filter-out \
    %_test.cpp %_fuzzer.cpp $(FTXUI_COMP_UNUSED), \
    $(wildcard $(FTXUI_ROOT)/src/ftxui/component/*.cpp))

FTXUI_SRCS := $(FTXUI_SCREEN_SRCS) $(FTXUI_DOM_SRCS) $(FTXUI_COMP_SRCS)

# ── object files ──────────────────────────────────────────────────────────────
GAME_OBJS  := $(patsubst %.cpp, $(BUILD)/game/%.o,  $(GAME_SRCS))
FTXUI_OBJS := $(patsubst $(FTXUI_ROOT)/src/%.cpp, $(BUILD)/ftxui/%.o, $(FTXUI_SRCS))

ALL_OBJS := $(GAME_OBJS) $(FTXUI_OBJS)

# ── rules ─────────────────────────────────────────────────────────────────────
.PHONY: all clean submodules

submodules:
	git submodule update --init --recursive

all: submodules $(TARGET)

$(TARGET): $(ALL_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/game/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GAME_INCS) $(FTXUI_INC) -c $< -o $@

$(BUILD)/ftxui/%.o: $(FTXUI_ROOT)/src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(FTXUI_INC) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET)
