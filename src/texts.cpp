#include "texts.h"

#include <cstdio>
#include <set>
#include <stdexcept>
#include <string>

#include "Resource/RZTextSheet.h"

// Colors and buttons
static bool IsCode(char16_t letter) {
  return letter <= u' ' || letter == 0xA0 || (letter >= 0xE000 && letter < 0xF900) ||
         (letter >= 0x900 && letter < 0xB00);
}

static void CheckLetters(const RZTextSheet& sheet, const RZFontSheet& font) {
  std::set<char16_t> missing;
  for (const RZTextSheet::Row& row : sheet.rows) {
    for (const char16_t letter : RZStringTable::FromUtf8(row.text)) {
      if (!IsCode(letter) && !font.Find(letter)) {
        missing.insert(letter);
      }
    }
  }
  for (const char16_t letter : missing) {
    std::printf("%s has no %s (U+%04X)\n", font.font.name.c_str(),
                RZStringTable::ToUtf8(std::u16string(1, letter)).c_str(), unsigned(letter));
  }
}

std::vector<RZBinaryData> LoadTexts(const std::filesystem::path& folder, const RZFontSheet& font) {
  const RZTextSheet::Voices voices = RZTextSheet::LoadVoices(folder / "voices.tsv");
  if (voices.empty()) {
    throw std::runtime_error("voices.tsv has no voices");
  }
  std::vector<RZBinaryData> files;
  for (const std::string name : {"game", "menus"}) {
    const RZTextSheet sheet = RZTextSheet::Load(folder / (name + ".tsv"));
    if (sheet.rows.empty()) {
      throw std::runtime_error(name + ".tsv has no texts");
    }
    CheckLetters(sheet, font);
    const std::string text = sheet.GetModText(voices);
    files.push_back({"text/" + name + ".toml", {text.begin(), text.end()}});
  }
  return files;
}
