#include <cstdio>
#include <filesystem>

#include "Package/PKChunkBuilders.h"
#include "fonts.h"
#include "texts.h"

using namespace PKChunkBuilders;

static int Make(const std::filesystem::path& folder, const std::filesystem::path& out) try {
  PKPackage pak = PKPackage();
  pak.insert(PackageRoot(0, "reeot_russian", "reeot_pack"));

  const Fonts fonts = LoadFonts(folder / "fonts");
  fonts.body.AddTo(pak);
  fonts.title.AddTo(pak);

  for (const RZBinaryData& text : LoadTexts(folder / "text", fonts.body)) {
    Library(pak, Gen_BinaryDataLibrary).insert(text.Build());
  }

  Link(pak);
  pak.WriteToFile(out, true);
  return 0;
} catch (const std::exception& error) {
  std::puts(error.what());
  return 1;
}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
  return argc == 3 ? Make(argv[1], argv[2]) : 2;
}
