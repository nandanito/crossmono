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
std::atomic<uint32_t> nextBar{0};   // the same, for a bar that waits until its page is on the panel
std::atomic<uint32_t> waitedMs{0};  // when the last such bar came onto the panel
std::atomic<uint8_t> overBookPages{0};

NavSlots slotsOnScreen(const GfxRenderer& renderer) {
  if (renderer.getOrientation() != GfxRenderer::Orientation::Portrait) return {};
  return unpackNavBar(drawnBar.load(std::memory_order_acquire), activityManager.visit());
}
}  // namespace

void setNavBar(const NavSlots& slots) {
  nextBar.store(0, std::memory_order_relaxed);
  drawnBar.store(packNavBar(slots, activityManager.visit()), std::memory_order_relaxed);
}

void setPageNavBar(const NavSlots& slots) {
  const uint32_t visit = activityManager.visit();
  if (navBarWaitsForPanel(unpackNavBar(drawnBar.load(std::memory_order_relaxed), visit), slots)) {
    nextBar.store(packNavBar(slots, visit), std::memory_order_relaxed);
  } else {
    setNavBar(slots);
  }
}

void beginNavBarFrame() {
  nextBar.store(0, std::memory_order_relaxed);
  drawnBar.fetch_or(NAV_BAR_REDRAWING, std::memory_order_relaxed);
}

void finishNavBarFrame() {
  uint32_t bar = drawnBar.load(std::memory_order_relaxed);
  const uint32_t next = nextBar.exchange(0, std::memory_order_relaxed);
  if (next != 0) waitedMs.store(millis(), std::memory_order_relaxed);
  // Only the marked bar: the loop task may have recorded the next screen's in the meantime.
  if (bar & NAV_BAR_REDRAWING) {
    drawnBar.compare_exchange_strong(bar, next, std::memory_order_release, std::memory_order_relaxed);
  }
}

void clearNavBar() {
  nextBar.store(0, std::memory_order_relaxed);
  drawnBar.store(0, std::memory_order_relaxed);
}

int pageNavBarHeight(const GfxRenderer& renderer) {
  const bool portrait = renderer.getOrientation() == GfxRenderer::Orientation::Portrait;
  return pageHasNavBar(portrait, SETTINGS.uiTheme == CrossPointSettings::CROSSMONO, SETTINGS.readerNavBar != 0)
             ? NAV_BAR_HEIGHT
             : 0;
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
  if (navSlotAt(slotsOnScreen(renderer), x, y, renderer.getScreenWidth(), renderer.getScreenHeight()) != slot) {
    return false;
  }
  // A tap counts when the finger lifts. If it came down before Home replaced Back on the panel, it was meant for Back.
  return slot != NavSlot::Home || gpio.lastTouchHeldMs() <= millis() - waitedMs.load(std::memory_order_relaxed);
}

#else

void setNavBar(const NavSlots&) {}
void setPageNavBar(const NavSlots&) {}
void beginNavBarFrame() {}
void finishNavBarFrame() {}
void clearNavBar() {}
int pageNavBarHeight(const GfxRenderer&) { return 0; }
void drawPageNavBar(GfxRenderer&, bool, bool) {}
void restorePageNavBar(const GfxRenderer&) {}
OverBookPage::OverBookPage() {}
OverBookPage::~OverBookPage() {}
bool overBookPage() { return false; }
bool navBarHasStrip() { return false; }
bool navBarCovers(const GfxRenderer&, float, float) { return false; }
bool navBarTapped(const HalGPIO&, const GfxRenderer&, NavSlot) { return false; }

#endif  // FREEINK_DEVICE_PAPERMONO

}  // namespace mono
