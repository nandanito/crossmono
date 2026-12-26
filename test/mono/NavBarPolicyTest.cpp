#include <gtest/gtest.h>

#include <utility>

#include "mono/NavBarPolicy.h"

namespace {

using mono::NavScreen;
using mono::NavSlot;
using mono::NavSlots;

constexpr int WIDTH = 480;
constexpr int HEIGHT = 800;
constexpr int TOP = HEIGHT - mono::NAV_BAR_HEIGHT;

// Raw front buttons in the order in which the screens pass their labels (HalGPIO::BTN_BACK and so on).
constexpr uint8_t BUTTONS[4] = {0, 1, 2, 3};

// --- The slot table of ADR 0017 ---

TEST(NavBarSlots, ScreenWithABackLabel) {
  constexpr NavSlots slots =
      mono::navSlots({.portrait = true, .home = false, .hasBack = true, .backGoesHome = false, .controlCenter = true});
  EXPECT_EQ(slots, (NavSlots{NavSlot::Back, NavSlot::Home, NavSlot::ControlCenter}));
}

TEST(NavBarSlots, ScreenWithoutABackLabelStillGoesHome) {
  constexpr NavSlots slots =
      mono::navSlots({.portrait = true, .home = false, .hasBack = false, .backGoesHome = false, .controlCenter = true});
  EXPECT_EQ(slots, (NavSlots{NavSlot::Empty, NavSlot::Home, NavSlot::ControlCenter}));
}

TEST(NavBarSlots, BackThatSaysHomeIsTheOnlyHome) {
  // File browser at the top folder, Library. It is Home and not Back, so that a slow tap works too.
  constexpr NavSlots slots =
      mono::navSlots({.portrait = true, .home = false, .hasBack = true, .backGoesHome = true, .controlCenter = true});
  EXPECT_EQ(slots, (NavSlots{NavSlot::Home, NavSlot::Empty, NavSlot::ControlCenter}));
}

TEST(NavBarSlots, HomeShowsTheModel) {
  constexpr NavSlots resume =
      mono::navSlots({.portrait = true, .home = true, .hasBack = true, .backGoesHome = false, .controlCenter = true});
  EXPECT_EQ(resume, (NavSlots{NavSlot::Back, NavSlot::Model, NavSlot::ControlCenter}));
  constexpr NavSlots noBook =
      mono::navSlots({.portrait = true, .home = true, .hasBack = false, .backGoesHome = false, .controlCenter = true});
  EXPECT_EQ(noBook, (NavSlots{NavSlot::Empty, NavSlot::Model, NavSlot::ControlCenter}));
}

TEST(NavBarSlots, RotatedScreenHasNoBar) {
  for (const bool home : {false, true}) {
    for (const bool back : {false, true}) {
      EXPECT_TRUE(mono::navSlots(
                      {.portrait = false, .home = home, .hasBack = back, .backGoesHome = false, .controlCenter = true})
                      .empty());
    }
  }
}

TEST(NavBarSlots, UsbDriveAndBusyScreensHaveNoControlCenter) {
  constexpr NavSlots slots =
      mono::navSlots({.portrait = true, .home = false, .hasBack = true, .backGoesHome = false, .controlCenter = false});
  EXPECT_EQ(slots, (NavSlots{NavSlot::Back, NavSlot::Home, NavSlot::Empty}));
}

TEST(NavBarSlots, EveryPortraitScreenHasAWayOut) {
  for (const bool back : {false, true}) {
    for (const bool goesHome : {false, true}) {
      const NavSlots slots = mono::navSlots(
          {.portrait = true, .home = false, .hasBack = back, .backGoesHome = goesHome, .controlCenter = true});
      EXPECT_TRUE(slots.centre == NavSlot::Home || slots.left == NavSlot::Home);
    }
  }
}

// --- The page of a book ---

TEST(NavBarPage, HasHomeMenuAndControlCenter) {
  EXPECT_EQ(mono::pageNavSlots(false), (NavSlots{NavSlot::Home, NavSlot::Menu, NavSlot::ControlCenter}));
}

TEST(NavBarPage, HasBackInPlaceOfHomeAfterALink) {
  // Not NavSlot::Back: that is the Back button, which in a book also means Home or the file browser.
  EXPECT_EQ(mono::pageNavSlots(true), (NavSlots{NavSlot::LinkBack, NavSlot::Menu, NavSlot::ControlCenter}));
}

TEST(NavBarPage, HomeWaitsUntilBackIsOffThePanel) {
  constexpr NavSlots page = mono::pageNavSlots(false);
  constexpr NavSlots linkPage = mono::pageNavSlots(true);
  EXPECT_TRUE(mono::navBarWaitsForPanel(linkPage, page));
  EXPECT_FALSE(mono::navBarWaitsForPanel(linkPage, linkPage));
  // The other way round a page with pictures shows its bar long before it is finished.
  EXPECT_FALSE(mono::navBarWaitsForPanel(page, linkPage));
  EXPECT_FALSE(mono::navBarWaitsForPanel(page, page));
  EXPECT_FALSE(mono::navBarWaitsForPanel({}, page));
}

TEST(NavBarPage, NeedsPortraitTheThemeAndTheSetting) {
  EXPECT_TRUE(mono::pageHasNavBar(true, true, true));
  EXPECT_FALSE(mono::pageHasNavBar(false, true, true));
  EXPECT_FALSE(mono::pageHasNavBar(true, false, true));
  EXPECT_FALSE(mono::pageHasNavBar(true, true, false));
}

TEST(NavBarPage, MenuIsTheMiddleThird) {
  constexpr NavSlots PAGE = mono::pageNavSlots(false);
  EXPECT_EQ(mono::navSlotAt(PAGE, 159, TOP, WIDTH, HEIGHT), NavSlot::Home);
  EXPECT_EQ(mono::navSlotAt(PAGE, 160, TOP, WIDTH, HEIGHT), NavSlot::Menu);
  EXPECT_EQ(mono::navSlotAt(PAGE, 319, HEIGHT - 1, WIDTH, HEIGHT), NavSlot::Menu);
  EXPECT_EQ(mono::navSlotAt(PAGE, 320, TOP, WIDTH, HEIGHT), NavSlot::ControlCenter);
}

TEST(NavBarPage, OtherScreensHaveNoSlotOfThePage) {
  for (const bool home : {false, true}) {
    for (const bool back : {false, true}) {
      const NavSlots slots = mono::navSlots(
          {.portrait = true, .home = home, .hasBack = back, .backGoesHome = false, .controlCenter = true});
      for (const NavSlot slot : {slots.left, slots.centre, slots.right}) {
        EXPECT_NE(slot, NavSlot::Menu);
        EXPECT_NE(slot, NavSlot::LinkBack);
      }
    }
  }
}

// --- The Back label ---

TEST(NavBarBackLabel, IsTheFirstLabelByDefault) {
  constexpr const char* LABELS[4] = {"Back", "Select", "Up", "Down"};
  EXPECT_STREQ(mono::navBackLabel(LABELS, BUTTONS, 0), "Back");
}

TEST(NavBarBackLabel, FollowsTheButtonMapping) {
  // A settings file from a board where the user moved Back to the last button.
  constexpr const char* LABELS[4] = {"Down", "Select", "Up", "Back"};
  EXPECT_STREQ(mono::navBackLabel(LABELS, BUTTONS, 3), "Back");
}

TEST(NavBarBackLabel, UnknownButtonGivesNoLabel) {
  constexpr const char* LABELS[4] = {"Back", "Select", "Up", "Down"};
  EXPECT_EQ(mono::navBackLabel(LABELS, BUTTONS, 9), nullptr);
}

// --- Taps ---

constexpr NavSlots ALL{NavSlot::Back, NavSlot::Home, NavSlot::ControlCenter};

TEST(NavBarTap, EachThirdIsItsSlot) {
  for (const int y : {TOP, HEIGHT - 1}) {
    EXPECT_EQ(mono::navSlotAt(ALL, 0, y, WIDTH, HEIGHT), NavSlot::Back);
    EXPECT_EQ(mono::navSlotAt(ALL, 159, y, WIDTH, HEIGHT), NavSlot::Back);
    EXPECT_EQ(mono::navSlotAt(ALL, 160, y, WIDTH, HEIGHT), NavSlot::Home);
    EXPECT_EQ(mono::navSlotAt(ALL, 319, y, WIDTH, HEIGHT), NavSlot::Home);
    EXPECT_EQ(mono::navSlotAt(ALL, 320, y, WIDTH, HEIGHT), NavSlot::ControlCenter);
    EXPECT_EQ(mono::navSlotAt(ALL, 479, y, WIDTH, HEIGHT), NavSlot::ControlCenter);
  }
}

TEST(NavBarTap, TheRowAboveIsNotTheBar) {
  EXPECT_FALSE(mono::navBarContains(240, TOP - 1, WIDTH, HEIGHT));
  EXPECT_TRUE(mono::navBarContains(240, TOP, WIDTH, HEIGHT));
  EXPECT_EQ(mono::navSlotAt(ALL, 240, TOP - 1, WIDTH, HEIGHT), NavSlot::Empty);
}

TEST(NavBarTap, OutsideTheScreen) {
  for (const auto& [x, y] : {std::pair{-1, TOP}, {WIDTH, TOP}, {0, HEIGHT}}) {
    EXPECT_FALSE(mono::navBarContains(x, y, WIDTH, HEIGHT));
    EXPECT_EQ(mono::navSlotAt(ALL, x, y, WIDTH, HEIGHT), NavSlot::Empty);
  }
}

// --- The recorded bar ---

TEST(NavBarRecord, KeepsTheSlotsOfItsScreen) {
  constexpr NavSlots home{NavSlot::Empty, NavSlot::Model, NavSlot::ControlCenter};
  for (const uint32_t visit : {0u, 1u, 4711u}) {
    EXPECT_EQ(mono::unpackNavBar(mono::packNavBar(ALL, visit), visit), ALL);
    EXPECT_EQ(mono::unpackNavBar(mono::packNavBar(home, visit), visit), home);
  }
}

TEST(NavBarRecord, IsNothingOnAnotherScreen) {
  const uint32_t packed = mono::packNavBar(ALL, 7);
  EXPECT_TRUE(mono::unpackNavBar(packed, 6).empty());
  EXPECT_TRUE(mono::unpackNavBar(packed, 8).empty());
}

TEST(NavBarRecord, NoBarIsZeroAndMatchesNoScreen) {
  EXPECT_EQ(mono::packNavBar({}, 7), 0u);
  EXPECT_TRUE(mono::unpackNavBar(0, 0).empty());
  EXPECT_TRUE(mono::unpackNavBar(0, 7).empty());
}

TEST(NavBarRecord, StaysValidWhileItsScreenIsDrawnAgain) {
  const uint32_t packed = mono::packNavBar(ALL, 7);
  EXPECT_EQ(packed & mono::NAV_BAR_REDRAWING, 0u);
  EXPECT_EQ(mono::unpackNavBar(packed | mono::NAV_BAR_REDRAWING, 7), ALL);
  EXPECT_TRUE(mono::unpackNavBar(packed | mono::NAV_BAR_REDRAWING, 8).empty());
  // A mark without a bar is still no bar.
  EXPECT_TRUE(mono::unpackNavBar(mono::NAV_BAR_REDRAWING, 0).empty());
}

TEST(NavBarRecord, EverySlotLeavesTheMarkFree) {
  for (const NavSlot slot :
       {NavSlot::Back, NavSlot::Home, NavSlot::Model, NavSlot::ControlCenter, NavSlot::Menu, NavSlot::LinkBack}) {
    const NavSlots slots{slot, slot, slot};
    EXPECT_EQ(mono::packNavBar(slots, 7) & mono::NAV_BAR_REDRAWING, 0u);
    EXPECT_EQ(mono::unpackNavBar(mono::packNavBar(slots, 7), 7), slots);
  }
}

TEST(NavBarRecord, SurvivesALargeVisitNumber) {
  // Only the low 20 bits of the number are kept.
  constexpr uint32_t visit = 0xFFFFF;
  EXPECT_EQ(mono::unpackNavBar(mono::packNavBar(ALL, visit), visit), ALL);
  EXPECT_EQ(mono::unpackNavBar(mono::packNavBar(ALL, visit + 1), visit + 1), ALL);
  EXPECT_TRUE(mono::unpackNavBar(mono::packNavBar(ALL, visit), visit + 1).empty());
}

}  // namespace
