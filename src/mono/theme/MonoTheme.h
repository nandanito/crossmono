#pragma once

#include <BoardConfig.h>

#if FREEINK_DEVICE_PAPERMONO

#include "components/themes/lyra/LyraTheme.h"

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

class MonoTheme : public LyraTheme {};

}  // namespace mono

#endif  // FREEINK_DEVICE_PAPERMONO
