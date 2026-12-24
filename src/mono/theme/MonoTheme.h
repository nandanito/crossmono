#pragma once

#include <BoardConfig.h>

#if FREEINK_DEVICE_PAPERMONO

#include "components/themes/lyra/LyraTheme.h"
#include "mono/NavBar.h"

// The CrossMono theme (ADR 0017): Lyra, with CrossMono's changes on top. PaperMono builds only.
namespace mono {

namespace MonoMetrics {
// A copy of Lyra's values; change single fields here, never list them all. LyraTheme draws with its own constants, so
// a changed field may also need its drawing method overridden in MonoTheme.
constexpr ThemeMetrics values = [] {
  ThemeMetrics v = LyraMetrics::values;
  return v;
}();
}  // namespace MonoMetrics

// The strip for the button hints, which CrossPoint's themes leave out on a touch board, shows the navigation bar
// (mono/NavBar.h). UITheme::getMetrics() keeps the strip's height for this theme.
class MonoTheme : public LyraTheme {
 public:
  ~MonoTheme() override;
  void drawHeader(const GfxRenderer& renderer, Rect rect, const char* title, const char* subtitle = nullptr,
                  bool backButton = true) const override;
  void drawButtonHints(GfxRenderer& renderer, const char* btn1, const char* btn2, const char* btn3,
                       const char* btn4) const override;

 private:
  // The header drawn last was Home's. Home draws its header and then its hints, in one render.
  mutable bool homeHeader = false;
};

}  // namespace mono

#endif  // FREEINK_DEVICE_PAPERMONO
