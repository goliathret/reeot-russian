#pragma once

#include <filesystem>

#include "Resource/RZFontSheet.h"

struct Fonts {
  RZFontSheet body;
  RZFontSheet title;
};

Fonts LoadFonts(const std::filesystem::path& folder);
