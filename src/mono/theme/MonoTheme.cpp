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
      button.state = fui::StateDisabled;  // no outline: a label, not a button
      break;
    case NavSlot::ControlCenter:
      button.icon = fui::bitmapFromIcon(icon_sliders_horizontal_24);
      break;
  }
  return button;
}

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
  if (overBookPage()) {
    clearNavBar();
    return;
  }
  const int width = renderer.getScreenWidth();
  const int top = renderer.getScreenHeight() - NAV_BAR_HEIGHT;
  const bool portrait = renderer.getOrientation() == GfxRenderer::Orientation::Portrait;
  if (renderer.getRenderMode() != GfxRenderer::BW && !renderer.grayPlanesAreAbsolute()) {
    // A grey pass over an image: zero bits keep the bar of the 1-bit pass, as in LyraTheme::drawButtonHints().
    if (portrait) renderer.fillRect(0, top, width, NAV_BAR_HEIGHT, true);
    return;
  }

  const char* const labels[4] = {btn1, btn2, btn3, btn4};
  const char* back = backLabel(labels);
  const auto backSays = [back](const char* label) { return back != nullptr && strcmp(back, label) == 0; };
  // Behind "Cancel" is a download or a connection, which blocks the control center or is over soon.
  const bool controlCenter = !activityManager.requiresExclusiveStorageLoop() && !backSays(tr(STR_CANCEL));
  const NavSlots slots = navSlots({.portrait = portrait,
                                   .home = homeHeader,
                                   .hasBack = back != nullptr,
                                   .backGoesHome = backSays(tr(STR_HOME)),
                                   .controlCenter = controlCenter});
  homeHeader = false;
  setNavBar(slots);
  if (slots.empty()) return;

  renderer.fillRect(0, top, width, NAV_BAR_HEIGHT, false);  // the image viewer draws under the strip
  renderer.drawLine(0, top, width - 1, top);

  // Used only while drawing, and one screen draws at a time; its styles are too big for the stack.
  static fui::GestureBarProps bar;
  bar.left = barButton(slots.left, back);
  if (slots.left != NavSlot::Empty) bar.left.label = back;  // also for Home, where it is the screen's own label
  bar.center = barButton(slots.centre, back);
  bar.right = barButton(slots.right, back);
  int bezelTop, bezelRight, bezelBottom, bezelLeft;
  renderer.getOrientedViewableTRBL(&bezelTop, &bezelRight, &bezelBottom, &bezelLeft);
  const fui::Rect row{static_cast<int16_t>(bezelLeft + SIDE_GAP), static_cast<int16_t>(top + RULE_GAP),
                      static_cast<int16_t>(width - bezelLeft - bezelRight - 2 * SIDE_GAP),
                      static_cast<int16_t>(NAV_BAR_HEIGHT - RULE_GAP - bezelBottom - 1)};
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
  bar.styles.normal.border = fui::Paint::solid(fui::Color::Black);
  bar.styles.normal.borderWidth = 1;
  bar.styles.normal.radius = static_cast<uint8_t>(MonoMetrics::values.controlRadius);
  // Draws only: this frame drops touch areas. The taps are in mono/NavBar.cpp.
  fui::GfxRendererFrame<1> ui(renderer, SMALL_FONT_ID, UI_10_FONT_ID, UI_12_FONT_ID);
  fui::gestureBar(ui.frame, row, bar);
}

}  // namespace mono

#endif  // FREEINK_DEVICE_PAPERMONO
