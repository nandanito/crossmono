#include <gtest/gtest.h>

#include <optional>

#include "mono/theme/ThemeSwitch.h"

namespace {

using mono::ThemeSettings;

// CrossPointSettings::UI_THEME
constexpr uint8_t LYRA = 1;
constexpr uint8_t COVER_GRID = 4;
constexpr uint8_t CROSSMONO = 5;

struct File {
  std::optional<uint8_t> uiTheme;
  std::optional<uint8_t> readerNavBar;
};

// What CrossPointSettings::fromJson() does with the two keys: a missing or invalid one keeps the value in memory.
ThemeSettings load(const File& file) {
  ThemeSettings settings = mono::themeBeforeLoad(CROSSMONO);
  if (file.uiTheme && *file.uiTheme <= CROSSMONO) settings.uiTheme = *file.uiTheme;
  if (file.readerNavBar && *file.readerNavBar <= 1) settings.readerNavBar = *file.readerNavBar;
  return settings;
}

ThemeSettings start(const File& file) { return mono::themeAfterLoad(load(file), CROSSMONO); }

TEST(ThemeSwitch, NoFileGivesOurThemeWithTheBar) { EXPECT_EQ(start({}), (ThemeSettings{CROSSMONO, 1})); }

TEST(ThemeSwitch, AnOlderFileIsSwitchedWhateverItsTheme) {
  for (uint8_t theme = 0; theme <= CROSSMONO; ++theme) {
    EXPECT_EQ(start({theme, std::nullopt}), (ThemeSettings{CROSSMONO, 1})) << int{theme};
  }
}

TEST(ThemeSwitch, HappensOnce) {
  const ThemeSettings first = start({LYRA, std::nullopt});
  // The user goes back to Lyra; both keys are saved.
  EXPECT_EQ(start({LYRA, first.readerNavBar}), (ThemeSettings{LYRA, 1}));
}

TEST(ThemeSwitch, AFileWithTheKeyIsLeftAlone) {
  // Also the bar that is off, and a development build that has the key and never switched.
  for (const uint8_t bar : {0, 1}) {
    EXPECT_EQ(start({COVER_GRID, bar}), (ThemeSettings{COVER_GRID, bar}));
    EXPECT_EQ(start({CROSSMONO, bar}), (ThemeSettings{CROSSMONO, bar}));
  }
}

TEST(ThemeSwitch, IsRepeatedWhenItWasNotSaved) {
  // loadFromFile() can save the file itself, before the switch, when it updates an old format. A power cut right after
  // that leaves the value from before the load in the file.
  const ThemeSettings resaved = load({LYRA, std::nullopt});
  EXPECT_EQ(resaved, (ThemeSettings{LYRA, mono::NAV_BAR_NOT_IN_FILE}));
  EXPECT_EQ(start({resaved.uiTheme, resaved.readerNavBar}), (ThemeSettings{CROSSMONO, 1}));
}

}  // namespace
