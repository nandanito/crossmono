#pragma once

#include <cstdint>

// The CrossMono theme is the default on the PaperMono, and a device that updates is switched to it once (ADR 0017).
// readerNavBar came with the theme, so a settings file without it is older than the theme.
namespace mono {

struct ThemeSettings {
  uint8_t uiTheme;
  uint8_t readerNavBar;

  constexpr bool operator==(const ThemeSettings&) const = default;
};

// readerNavBar before the file is loaded. CrossPointSettings::fromJson() keeps the value in memory when the file has no
// 0 or 1 for it, so this one is still there after an older file, and also after a file that was saved with it.
constexpr uint8_t NAV_BAR_NOT_IN_FILE = 0xFF;

constexpr ThemeSettings themeBeforeLoad(const uint8_t monoTheme) { return {monoTheme, NAV_BAR_NOT_IN_FILE}; }

constexpr ThemeSettings themeAfterLoad(const ThemeSettings& loaded, const uint8_t monoTheme) {
  return loaded.readerNavBar == NAV_BAR_NOT_IN_FILE ? ThemeSettings{monoTheme, 1} : loaded;
}

// Called in setup(), right before and right after SETTINGS.loadFromFile(). `fileLoaded` is what that returned: without
// a file, or with one that could not be read, nothing is saved, so that defaults never replace the user's settings.
// On other boards both do nothing.
void presetTheme();
void switchThemeOnce(bool fileLoaded);

}  // namespace mono
