#pragma once
#include <ftxui/dom/elements.hpp>

// Returns one frame as an FTXUI element.
// canvas_w / canvas_h are in canvas units (terminal cols * 2, terminal rows * 4).
ftxui::Element render_frame(int canvas_w, int canvas_h);
