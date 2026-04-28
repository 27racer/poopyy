#pragma once
#include <ftxui/screen/color.hpp>
#include <string>
#include <vector>

using namespace ftxui;

// Colors
extern const Color kGold;
extern const Color kOrange;
extern const Color kRed;
extern const Color kDim;
extern const Color kWhite;
extern const Color kGray;
extern const Color kBgDark;

// Title
extern const std::vector<std::string> kTitle;

// Utility
std::string RepeatChar(const std::string& ch, int n);