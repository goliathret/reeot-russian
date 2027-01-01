#include "fonts.h"

Fonts LoadFonts(const std::filesystem::path& folder) {
  return {RZFontSheet::Load(folder / "TempusGothic.json"),
          RZFontSheet::Load(folder / "SansaCon-UltraBlack.json")};
}
