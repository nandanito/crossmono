#pragma once

#include <cstddef>
#include <cstdint>

// What the navigation bar shows and which slot a tap hits (ADR 0017). Pure functions, tested on the host; the bar's
// state is in mono/NavBar.h and its drawing in mono/theme/MonoTheme.cpp.
namespace mono {

// Height of the strip at the bottom of the screen. MonoTheme.cpp checks that it is the theme's buttonHintsHeight.
constexpr int NAV_BAR_HEIGHT = 40;

enum class NavSlot : uint8_t {
  Empty,
  Back,           // the screen's own Back, under the screen's own label ("Back", "Cancel", "Resume")
  Home,           // goes Home
  Model,          // the model's name on Home: a label, not a button
  ControlCenter,  // opens the control center
  Menu,           // opens the reader menu, on the page of a book
  LinkBack,       // returns to where a link was followed, on the page that it opened
};

struct NavSlots {
  NavSlot left = NavSlot::Empty;
  NavSlot centre = NavSlot::Empty;
  NavSlot right = NavSlot::Empty;

  constexpr bool operator==(const NavSlots&) const = default;
  constexpr bool empty() const { return *this == NavSlots{}; }
};

// What the theme knows when a screen asks for its button hints.
struct NavScreen {
  bool portrait;       // the bar exists in Portrait only
  bool home;           // the Home screen
  bool hasBack;        // the screen passed a Back label
  bool backGoesHome;   // and that label is "Home": file browser at the top folder, Library
  bool controlCenter;  // the control center can open here: not on USB Drive, and not while a screen is busy
};

constexpr NavSlots navSlots(const NavScreen& screen) {
  if (!screen.portrait) return {};
  NavSlots slots;
  const bool homeOnTheLeft = screen.hasBack && screen.backGoesHome;
  // Home itself, not Back: the file browser ignores a long Back at its top folder, and a slow tap would be one.
  if (screen.hasBack) slots.left = homeOnTheLeft ? NavSlot::Home : NavSlot::Back;
  if (screen.home) {
    slots.centre = NavSlot::Model;
  } else if (!homeOnTheLeft) {
    slots.centre = NavSlot::Home;
  }
  if (screen.controlCenter) slots.right = NavSlot::ControlCenter;
  return slots;
}

// The bar on the page of a book, below the status bar. `linkPage`: a link opened this page (mono/LinkPage.h). Its Back
// is a slot of its own and not the Back button, which can also leave the book (ReaderUtils::handleBackNavigation()).
constexpr NavSlots pageNavSlots(const bool linkPage) {
  return {linkPage ? NavSlot::LinkBack : NavSlot::Home, NavSlot::Menu, NavSlot::ControlCenter};
}

// Whether the old bar keeps its taps until the page that is being drawn is on the panel. Until then the panel shows
// Back where Home will be, and a second tap on Back must not leave the book. Other bars count as soon as they are
// drawn.
constexpr bool navBarWaitsForPanel(const NavSlots& old, const NavSlots& next) {
  return old.left == NavSlot::LinkBack && next.left != NavSlot::LinkBack;
}

// The page is laid out without the bar's room when there is none, so the same condition decides about both.
constexpr bool pageHasNavBar(const bool portrait, const bool monoTheme, const bool readerNavBar) {
  return portrait && monoTheme && readerNavBar;
}

// The screens pass their hint labels in the order of the front buttons, so Back is where the Back button is. That is
// not always the first label: a settings file from another board can map the buttons differently.
constexpr const char* navBackLabel(const char* const (&labels)[4], const uint8_t (&buttons)[4],
                                   const uint8_t backButton) {
  for (size_t i = 0; i < 4; ++i) {
    if (buttons[i] == backButton) return labels[i];
  }
  return nullptr;
}

// Whether a point is on the strip, and the slot under it. Each slot is a third of the width, so there are no gaps.
constexpr bool navBarContains(const int x, const int y, const int width, const int height) {
  return x >= 0 && x < width && y >= height - NAV_BAR_HEIGHT && y < height;
}
constexpr NavSlot navSlotAt(const NavSlots& slots, const int x, const int y, const int width, const int height) {
  if (!navBarContains(x, y, width, height)) return NavSlot::Empty;
  const int third = x * 3 / width;
  return third == 0 ? slots.left : third == 1 ? slots.centre : slots.right;
}

// The drawn bar in one word, so that the render task can write it and the loop task can read it without a lock: the
// slots, and the number of the screen they belong to (ActivityManager::visit()). A bar that was drawn for another
// screen gives no slots. 0 is "no bar".
//
// The mark says that the screen is being drawn again. The old bar is still on the panel then, so its slots stay valid
// until the new bar replaces them, or until the frame is finished without one.
constexpr uint32_t NAV_BAR_REDRAWING = 1u << 11;
constexpr uint32_t NAV_BAR_SLOTS = NAV_BAR_REDRAWING - 1;
constexpr uint32_t packNavBar(const NavSlots& slots, const uint32_t visit) {
  if (slots.empty()) return 0;
  return visit << 12 | static_cast<uint32_t>(slots.right) << 8 | static_cast<uint32_t>(slots.centre) << 4 |
         static_cast<uint32_t>(slots.left);
}
constexpr NavSlots unpackNavBar(const uint32_t packed, const uint32_t visit) {
  if ((packed & NAV_BAR_SLOTS) == 0 || packed >> 12 != (visit & 0xFFFFF)) return {};
  return {static_cast<NavSlot>(packed & 0xF), static_cast<NavSlot>(packed >> 4 & 0xF),
          static_cast<NavSlot>(packed >> 8 & 0x7)};
}

}  // namespace mono
