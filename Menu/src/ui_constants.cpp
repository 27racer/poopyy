#include "ui_constants.hpp"

// Colors
const Color kGold   = Color::RGB(255,185,0);
const Color kOrange = Color::RGB(255,100,20);
const Color kRed    = Color::RGB(220,40,40);
const Color kDim    = Color::RGB(100,80,40);
const Color kWhite  = Color::RGB(240,230,200);
const Color kGray   = Color::RGB(120,110,90);
const Color kBgDark = Color::RGB(10,6,2);

// Proper ULTRABILL ASCII (clear letters)
const std::vector<std::string> kTitle = {
"██╗   ██╗██╗     ████████╗██████╗  █████╗ ██████╗ ██╗   ██╗     ██╗     ",
"██║   ██║██║     ╚══██╔══╝██╔══██╗██╔══██╗██╔══██╗██║.  ██║     ██║     ",
"██║   ██║██║        ██║   ██████╔╝███████║██████╔╝██║.  ██║     ██║     ",
"██║   ██║██║        ██║   ██╔══██╗██╔══██║██╔══██╗██║.  ██║     ██║     ",
"╚██████╔╝███████╗   ██║   ██║  ██║██║  ██║██████╔╝██║   ███████╗███████╗",
" ╚═════╝ ╚══════╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝ ╚═╝   ╚══════╝╚══════╝"
};

// Utility
std::string RepeatChar(const std::string& ch, int n) {
  if (n <= 0) return "";
  std::string out;
  for (int i = 0; i < n; ++i) out += ch;
  return out;
}