#include "NavBar.h"

#include <BoardConfig.h>

#if FREEINK_DEVICE_PAPERMONO
#include <GfxRenderer.h>
#include <HalGPIO.h>

#include <atomic>

#include "CrossPointSettings.h"
#include "activities/ActivityManager.h"

extern GfxRenderer renderer;  // main.cpp
#endif

namespace mono {

#if FREEINK_DEVICE_PAPERMONO

namespace {
std::atomic<uint32_t> drawnBar{0};  // packNavBar()
std::atomic<uint8_t> overBookPages{0};

NavSlots slotsOnScreen(const GfxRenderer& renderer) {
  if (renderer.getOrientation() != GfxRenderer::Orientation::Portrait) return {};
  return unpackNavBar(drawnBar.load(std::memory_order_relaxed), activityManager.visit());
}
}  // namespace

void setNavBar(const NavSlots& slots) {
  drawnBar.store(packNavBar(slots, activityManager.visit()), std::memory_order_relaxed);
}

void beginNavBarFrame() { drawnBar.fetch_or(NAV_BAR_REDRAWING, std::memory_order_relaxed); }

void finishNavBarFrame() {
  uint32_t bar = drawnBar.load(std::memory_order_relaxed);
  // Only the marked bar: the loop task may have recorded the next screen's in the meantime.
  if (bar & NAV_BAR_REDRAWING) drawnBar.compare_exchange_strong(bar, 0, std::memory_order_relaxed);
}

void clearNavBar() { drawnBar.store(0, std::memory_order_relaxed); }

int pageNavBarHeight(const GfxRenderer& renderer) {
  const bool portrait = renderer.getOrientation() == GfxRenderer::Orientation::Portrait;
  return pageHasNavBar(portrait, SETTINGS.uiTheme == CrossPointSettings::CROSSMONO, SETTINGS.readerNavBar != 0)
             ? NAV_BAR_HEIGHT
             : 0;
}

void restorePageNavBar(const GfxRenderer& renderer) {
  setNavBar(pageNavBarHeight(renderer) != 0 ? PAGE_NAV_SLOTS : NavSlots{});
}

OverBookPage::OverBookPage() { overBookPages.fetch_add(1, std::memory_order_relaxed); }
OverBookPage::~OverBookPage() { overBookPages.fetch_sub(1, std::memory_order_relaxed); }
bool overBookPage() { return overBookPages.load(std::memory_order_relaxed) != 0; }

bool navBarHasStrip() {
  if (overBookPage()) return pageNavBarHeight(::renderer) != 0;
  return ::renderer.getOrientation() == GfxRenderer::Orientation::Portrait;
}

bool navBarCovers(const GfxRenderer& renderer, const float nx, const float ny) {
  if (slotsOnScreen(renderer).empty()) return false;
  int x = 0;
  int y = 0;
  renderer.tapToLogical(nx, ny, x, y);
  return navBarContains(x, y, renderer.getScreenWidth(), renderer.getScreenHeight());
}

bool navBarTapped(const HalGPIO& gpio, const GfxRenderer& renderer, const NavSlot slot) {
  float nx = 0.0f;
  float ny = 0.0f;
  if (!gpio.wasTouchTap(nx, ny)) return false;
  int x = 0;
  int y = 0;
  renderer.tapToLogical(nx, ny, x, y);
  return navSlotAt(slotsOnScreen(renderer), x, y, renderer.getScreenWidth(), renderer.getScreenHeight()) == slot;
}

#else

void setNavBar(const NavSlots&) {}
void beginNavBarFrame() {}
void finishNavBarFrame() {}
void clearNavBar() {}
int pageNavBarHeight(const GfxRenderer&) { return 0; }
void drawPageNavBar(GfxRenderer&, bool) {}
void restorePageNavBar(const GfxRenderer&) {}
OverBookPage::OverBookPage() {}
OverBookPage::~OverBookPage() {}
bool overBookPage() { return false; }
bool navBarHasStrip() { return false; }
bool navBarCovers(const GfxRenderer&, float, float) { return false; }
bool navBarTapped(const HalGPIO&, const GfxRenderer&, NavSlot) { return false; }

#endif  // FREEINK_DEVICE_PAPERMONO

}  // namespace mono
