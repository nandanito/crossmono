#include "MonoTheme.h"

#if FREEINK_DEVICE_PAPERMONO

#include <FreeInkUI.h>
#include <FreeInkUIGfxRenderer.h>
#include <FreeInkUIIcon.h>
#include <GfxRenderer.h>
#include <I18n.h>

#include <cstring>

#include "CrossPointSettings.h"
#include "MappedInputManager.h"
#include "activities/ActivityManager.h"
#include "fontIds.h"
#include "mono/Model.h"
#include "mono/images/navBarIcons.h"

namespace fui = freeink::ui;

namespace mono {

static_assert(NAV_BAR_HEIGHT == MonoMetrics::values.buttonHintsHeight, "the bar fills the strip");
static_assert(!MonoMetrics::values.homeContinueReadingInMenu, "drawHeader() knows Home by its header without a title");

namespace {

constexpr int RULE_GAP = 5;  // between the rule and the slots
constexpr int SIDE_GAP = 3;  // between the bezel and the outer slots
constexpr int GAP = 8;       // between two slots
constexpr int LABEL_HEIGHT = 27;

const char* backLabel(const char* const (&labels)[4]) {
  const auto order = MappedInputManager::frontButtonsInPhysicalOrder();
  const uint8_t buttons[4] = {order[0], order[1], order[2], order[3]};
  const char* label = navBackLabel(labels, buttons, SETTINGS.frontButtonBack);
  return label && label[0] ? label : nullptr;
}

fui::GestureBarButton barButton(const NavSlot slot, const char* back) {
  fui::GestureBarButton button;
  switch (slot) {
    case NavSlot::Empty:
      break;
    case NavSlot::Back:
      button.label = back;
      break;
    case NavSlot::Home:
      button.label = tr(STR_EOB_HOME);  // "Home" without the arrow of STR_HOME
      break;
    case NavSlot::Model:
      button.label = name();
      break;
    case NavSlot::ControlCenter:
      button.icon = fui::bitmapFromIcon(icon_sliders_horizontal_24);
      break;
    case NavSlot::Menu:
      button.label = tr(STR_NAV_BAR_MENU);
      break;
    case NavSlot::LinkBack:
      button.label = tr(STR_BACK);
      break;
  }
  return button;
}

// `back` is the screen's own label for the left slot, or null.
void drawBar(GfxRenderer& renderer, const NavSlots& slots, const char* back) {
  const int width = renderer.getScreenWidth();
  const int top = renderer.getScreenHeight() - NAV_BAR_HEIGHT;
  renderer.fillRect(0, top, width, NAV_BAR_HEIGHT, false);  // the image viewer draws under the strip
  renderer.drawLine(0, top, width - 1, top);

  // Used only while drawing, and one screen draws at a time; its styles are too big for the stack.
  static fui::GestureBarProps bar;
  bar.left = barButton(slots.left, back);
  if (back) bar.left.label = back;  // also for Home, where it is the screen's own label
  bar.center = barButton(slots.centre, back);
  bar.right = barButton(slots.right, back);
  int bezelTop, bezelRight, bezelBottom, bezelLeft;  // the bar needs the sides only
  renderer.getOrientedViewableTRBL(&bezelTop, &bezelRight, &bezelBottom, &bezelLeft);
  const fui::Rect row{static_cast<int16_t>(bezelLeft + SIDE_GAP), static_cast<int16_t>(top + RULE_GAP),
                      static_cast<int16_t>(width - bezelLeft - bezelRight - 2 * SIDE_GAP),
                      static_cast<int16_t>(NAV_BAR_HEIGHT - RULE_GAP)};
  // "PaperMono-Lite" and a few translations are too wide for a slot; then the whole bar takes the small font.
  constexpr int BUTTON_PADDING = 4;  // left and right, the default of fui::ButtonProps
  const int slotTextWidth = (row.width - 2 * GAP) / 3 - 2 * BUTTON_PADDING;
  const auto fits = [&](const char* label) {
    return !label || renderer.getTextWidth(UI_10_FONT_ID, label) <= slotTextWidth;
  };
  const bool allFit = fits(bar.left.label) && fits(bar.center.label);
  bar.text.font = allFit ? fui::GfxRendererTarget::FONT_BODY : fui::GfxRendererTarget::FONT_SMALL;
  bar.gap = GAP;
  bar.styles = fui::plainStyles();
  bar.styles.explicitlySet = true;

  // Draws only: this frame drops touch areas. The taps are in mono/NavBar.cpp.
  fui::GfxRendererFrame<1> ui(renderer, SMALL_FONT_ID, UI_10_FONT_ID, UI_12_FONT_ID);
  // A button is outlined, the model's name is not. The outlines run down to the edge of the screen, like Lyra's hints:
  // a line above the edge disappears behind the case when the device is seen from below.
  fui::Stack<3> cells(row, fui::Axis::Row, GAP);
  for (int i = 0; i < 3; ++i) cells.flex(1);
  cells.layout();
  const NavSlot slot[3] = {slots.left, slots.centre, slots.right};
  for (uint8_t i = 0; i < 3; ++i) {
    if (slot[i] == NavSlot::Empty || slot[i] == NavSlot::Model) continue;
    ui.target.stroke(cells.rect(i), fui::Paint::solid(fui::Color::Black), 1,
                     static_cast<uint8_t>(MonoMetrics::values.controlRadius), fui::CornerTopLeft | fui::CornerTopRight);
  }
  // The labels sit a little higher than the middle, in the part that is always visible.
  const fui::Rect labelRow{row.x, static_cast<int16_t>(row.y - 1), row.width, LABEL_HEIGHT};
  fui::gestureBar(ui.frame, labelRow, bar);
}

NavSlots pageSlots;  // the page's bar that was drawn last, also under the menu; guarded by the RenderLock

}  // namespace

// The next theme may draw no bar, and it does not know about ours.
MonoTheme::~MonoTheme() { clearNavBar(); }

void MonoTheme::drawHeader(const GfxRenderer& renderer, const Rect rect, const char* title, const char* subtitle,
                           const bool backButton) const {
  // A new frame of the screen. If it has a bar, drawButtonHints() follows; some states of a screen have none.
  beginNavBarFrame();
  // Only Home and the crash report have a header without a back button, and the crash report has a title.
  homeHeader = !backButton && title == nullptr;
  LyraTheme::drawHeader(renderer, rect, title, subtitle, backButton);
}

void MonoTheme::drawButtonHints(GfxRenderer& renderer, const char* btn1, const char* btn2, const char* btn3,
                                const char* btn4) const {
  if (overBookPage() && !navBarHasStrip()) {
    clearNavBar();
    return;
  }
  const bool portrait = renderer.getOrientation() == GfxRenderer::Orientation::Portrait;
  if (renderer.getRenderMode() != GfxRenderer::BW && !renderer.grayPlanesAreAbsolute()) {
    // A grey pass over an image: zero bits keep the bar of the 1-bit pass, as in LyraTheme::drawButtonHints().
    if (portrait) {
      renderer.fillRect(0, renderer.getScreenHeight() - NAV_BAR_HEIGHT, renderer.getScreenWidth(), NAV_BAR_HEIGHT,
                        true);
    }
    return;
  }

  const char* const labels[4] = {btn1, btn2, btn3, btn4};
  const char* back = backLabel(labels);
  const auto backSays = [back](const char* label) { return back != nullptr && strcmp(back, label) == 0; };
  // Behind "Cancel" is a download or a connection, behind "Exit" the file server. They read touches in a loop of their
  // own, which looks for Back and Home only.
  const bool busy = backSays(tr(STR_CANCEL)) || backSays(tr(STR_EXIT));
  const bool controlCenter = !busy && !activityManager.requiresExclusiveStorageLoop();
  const NavSlots slots = navSlots({.portrait = portrait,
                                   .home = homeHeader,
                                   .hasBack = back != nullptr,
                                   .backGoesHome = backSays(tr(STR_HOME)),
                                   .controlCenter = controlCenter});
  homeHeader = false;
  setNavBar(slots);
  if (slots.empty()) return;

  drawBar(renderer, slots, back);
}

void drawPageNavBar(GfxRenderer& renderer, const bool underMenu, const bool linkPage) {
  if (pageNavBarHeight(renderer) == 0) return;
  pageSlots = pageNavSlots(linkPage);
  // Not in the scan for glyphs before the page: it draws nothing, and the last screen is still on the panel.
  if (!underMenu && !renderer.isFontCacheScanning()) setPageNavBar(pageSlots);
  drawBar(renderer, pageSlots, nullptr);
}

void restorePageNavBar(const GfxRenderer& renderer) {
  setNavBar(pageNavBarHeight(renderer) != 0 ? pageSlots : NavSlots{});
}

}  // namespace mono

#endif  // FREEINK_DEVICE_PAPERMONO
