#pragma once

#include <filesystem>
#include <vector>

#include "Resource/RZBinaryData.h"
#include "Resource/RZFontSheet.h"

std::vector<RZBinaryData> LoadTexts(const std::filesystem::path& folder, const RZFontSheet& font);
