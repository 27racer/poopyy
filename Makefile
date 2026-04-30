CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
BUILD    := build

FTXUI := deps/ftxui
FINC  := -I$(FTXUI)/include -I$(FTXUI)/src

# ── FTXUI: screen module (all files — small and all required) ─────────────
FTXUI_SCREEN := \
    $(FTXUI)/src/ftxui/screen/box.cpp \
    $(FTXUI)/src/ftxui/screen/color.cpp \
    $(FTXUI)/src/ftxui/screen/color_info.cpp \
    $(FTXUI)/src/ftxui/screen/screen.cpp \
    $(FTXUI)/src/ftxui/screen/string.cpp \
    $(FTXUI)/src/ftxui/screen/terminal.cpp

# ── FTXUI: dom module (only elements used by this codebase) ───────────────
#   Used: text, hbox, vbox, filler, hcenter, separator, border, bold,
#         color, bgcolor, nothing, canvas — plus their layout machinery.
FTXUI_DOM := \
    $(FTXUI)/src/ftxui/dom/node.cpp \
    $(FTXUI)/src/ftxui/dom/node_decorator.cpp \
    $(FTXUI)/src/ftxui/dom/composite_decorator.cpp \
    $(FTXUI)/src/ftxui/dom/util.cpp \
    $(FTXUI)/src/ftxui/dom/text.cpp \
    $(FTXUI)/src/ftxui/dom/bold.cpp \
    $(FTXUI)/src/ftxui/dom/color.cpp \
    $(FTXUI)/src/ftxui/dom/hbox.cpp \
    $(FTXUI)/src/ftxui/dom/vbox.cpp \
    $(FTXUI)/src/ftxui/dom/flex.cpp \
    $(FTXUI)/src/ftxui/dom/separator.cpp \
    $(FTXUI)/src/ftxui/dom/border.cpp \
    $(FTXUI)/src/ftxui/dom/canvas.cpp \
    $(FTXUI)/src/ftxui/dom/reflect.cpp \
    $(FTXUI)/src/ftxui/dom/box_helper.cpp \
    $(FTXUI)/src/ftxui/dom/flexbox.cpp \
    $(FTXUI)/src/ftxui/dom/flexbox_config.cpp \
    $(FTXUI)/src/ftxui/dom/flexbox_helper.cpp

# ── FTXUI: component module (only what the codebase calls) ───────────────
#   Used: ScreenInteractive, Renderer, CatchEvent, Event, Loop.
#   Excluded: Button, Checkbox, Collapsible, Dropdown, Hoverable, Input,
#             Maybe, Menu, Modal, Radiobox, ResizableSplit, Slider, Window,
#             Animator, ComponentOptions, Container.
FTXUI_COMP := \
    $(FTXUI)/src/ftxui/component/component.cpp \
    $(FTXUI)/src/ftxui/component/event.cpp \
    $(FTXUI)/src/ftxui/component/loop.cpp \
    $(FTXUI)/src/ftxui/component/renderer.cpp \
    $(FTXUI)/src/ftxui/component/catch_event.cpp \
    $(FTXUI)/src/ftxui/component/screen_interactive.cpp \
    $(FTXUI)/src/ftxui/component/terminal_input_parser.cpp \
    $(FTXUI)/src/ftxui/component/util.cpp

FTXUI_SRCS := $(FTXUI_SCREEN) $(FTXUI_DOM) $(FTXUI_COMP)
FTXUI_OBJS := $(patsubst $(FTXUI)/src/%.cpp, $(BUILD)/ftxui/%.o, $(FTXUI_SRCS))

# ── Menu binary (ultrabill) ───────────────────────────────────────────────
MENU_SRCS := \
    Menu/src/main.cpp \
    Menu/src/ui_constants.cpp

MENU_INCS := -IMenu/src $(FINC)
MENU_OBJS := $(patsubst %.cpp, $(BUILD)/menu/%.o, $(MENU_SRCS))

# ── Game binary (baseplate level) ─────────────────────────────────────────
GAME_SRCS := \
    gameloop.cpp \
    resources/player_entity/src/player_entity_creator.cpp \
    resource_manager/current_state.cpp \
    systems/movement.cpp \
    systems/render.cpp \
    resources/map_assets/map.cpp \
    Menu/src/ui_constants.cpp

GAME_INCS := \
    -Iresources/player_entity/include \
    -Iresource_manager \
    -Isystems \
    -Iresources/map_assets \
    -IMenu/src \
    $(FINC)

GAME_OBJS := $(patsubst %.cpp, $(BUILD)/game/%.o, $(GAME_SRCS))

# ── Targets ───────────────────────────────────────────────────────────────
.PHONY: all clean submodules

all: submodules ultrabill game

submodules:
	git submodule update --init --recursive

ultrabill: $(MENU_OBJS) $(FTXUI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ -pthread

game: $(GAME_OBJS) $(FTXUI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ -pthread

# ── Compile rules ─────────────────────────────────────────────────────────
$(BUILD)/ftxui/%.o: $(FTXUI)/src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(FINC) -c $< -o $@

$(BUILD)/menu/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(MENU_INCS) -c $< -o $@

$(BUILD)/game/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GAME_INCS) -c $< -o $@

clean:
	rm -rf $(BUILD) ultrabill game
