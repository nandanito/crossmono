#include "ThemeSwitch.h"

#include <BoardConfig.h>

#if FREEINK_DEVICE_PAPERMONO
#include <Logging.h>

#include "CrossPointSettings.h"
#endif

namespace mono {

#if FREEINK_DEVICE_PAPERMONO

namespace {
void apply(const ThemeSettings& settings) {
  SETTINGS.uiTheme = settings.uiTheme;
  SETTINGS.readerNavBar = settings.readerNavBar;
}
}  // namespace

void presetTheme() { apply(themeBeforeLoad(CrossPointSettings::CROSSMONO)); }

void switchThemeOnce(const bool fileLoaded) {
  const ThemeSettings loaded{SETTINGS.uiTheme, SETTINGS.readerNavBar};
  const ThemeSettings next = themeAfterLoad(loaded, CrossPointSettings::CROSSMONO);
  if (next == loaded) return;
  apply(next);
  if (!fileLoaded) return;
  LOG_INF("MONO", "Settings from before the CrossMono theme: theme %u -> %u", loaded.uiTheme, next.uiTheme);
  SETTINGS.saveToFile();  // if it fails, the next start switches again
}

#else

void presetTheme() {}
void switchThemeOnce(bool) {}

#endif

}  // namespace mono
