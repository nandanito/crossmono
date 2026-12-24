#pragma once

#include "mono/NavBarPolicy.h"

class GfxRenderer;
class HalGPIO;

// The navigation bar's taps (ADR 0017), routed like the header's back arrow (components/HeaderBackTapTarget.h): the
// CrossMono theme records the bar it draws, and MappedInputManager turns a tap on a slot into Back, Home or the control
// center. With another theme, and on other boards, there is never a bar and every function here does nothing.
namespace mono {

// Records the bar that was just drawn for the screen in front; without slots, that there is none. Called where the
// screen is drawn: by the render task under RenderLock, or by the loop task from an activity's onEnter().
void setNavBar(const NavSlots& slots);

// The screen in front is drawn again from here on, perhaps without a bar. The old bar keeps its taps until the new one
// is recorded, or until finishNavBarFrame(), which the render task calls when the frame is on the panel.
void beginNavBarFrame();
void finishNavBarFrame();

// There is no bar any more, at once.
void clearNavBar();

// A member of the screens that draw on top of a book's page: text selection and the footnote picker. The page is laid
// out for the full screen, so a bar, and the room that these screens leave for it, would hide lines of its text. While
// such a screen exists there is no bar and no strip.
class OverBookPage {
 public:
  OverBookPage();
  ~OverBookPage();
  OverBookPage(const OverBookPage&) = delete;
  OverBookPage& operator=(const OverBookPage&) = delete;
};
bool overBookPage();

// True when screens leave the strip free for the bar: in Portrait, and not over a book's page. UITheme::getMetrics()
// asks.
bool navBarHasStrip();

// True when a touch, in HalGPIO's normalized coordinates, is on the bar that is on the screen now. It then belongs to
// the bar and not to the row or the page above it, also where a slot is empty.
bool navBarCovers(const GfxRenderer& renderer, float nx, float ny);

// True in the input frame in which a tap ends on this slot.
bool navBarTapped(const HalGPIO& gpio, const GfxRenderer& renderer, NavSlot slot);

}  // namespace mono
