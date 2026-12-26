#include "CleanRefresh.h"

#include <BoardConfig.h>

#if FREEINK_DEVICE_PAPERMONO
#include <GfxRenderer.h>
#include <HalDisplay.h>

#include "CrossPointSettings.h"
#include "activities/RenderLock.h"
#endif

namespace mono {

#if FREEINK_DEVICE_PAPERMONO

namespace {
bool afterKeyboard = false;
}  // namespace

void beginScreenFrame(const GfxRenderer& renderer, const bool newScreen) {
  if (!newScreen) return;
  if (screenStartsClean(display.refreshesSinceClean(), SETTINGS.getRefreshFrequency(), afterKeyboard)) {
    renderer.promoteNextRefresh(HalDisplay::FULL_REFRESH);
  }
  afterKeyboard = false;
}

void beginPageFrame(const GfxRenderer& renderer) {
  if (pageStartsClean(display.refreshesSinceClean(), SETTINGS.getRefreshFrequency())) {
    renderer.promoteNextRefresh(HalDisplay::FULL_REFRESH);
  }
}

void keyboardClosed() { afterKeyboard = true; }

void cleanNextRefresh(const GfxRenderer& renderer) {
  RenderLock lock;
  renderer.promoteNextRefresh(HalDisplay::FULL_REFRESH);
}

void cleanForSleep(const GfxRenderer& renderer) {
  RenderLock lock;
  for (int i = 1; i < CLEANS_BEFORE_SLEEP; ++i) renderer.displayBuffer(HalDisplay::FULL_REFRESH);
  renderer.promoteNextRefresh(HalDisplay::FULL_REFRESH);
}

#else

void beginScreenFrame(const GfxRenderer&, bool) {}
void beginPageFrame(const GfxRenderer&) {}
void keyboardClosed() {}
void cleanNextRefresh(const GfxRenderer&) {}
void cleanForSleep(const GfxRenderer&) {}

#endif

}  // namespace mono
