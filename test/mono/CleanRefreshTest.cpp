#include <gtest/gtest.h>

#include "mono/CleanRefresh.h"

namespace {

constexpr int NEVER = INT_MAX;  // CrossPointSettings::getRefreshFrequency()

// Turns `pages` pages after a clean refresh and returns how many of them were clean.
int cleanPages(const int pages, const int every) {
  int refreshes = 0;
  int clean = 0;
  for (int i = 0; i < pages; ++i) {
    if (mono::pageStartsClean(refreshes, every)) {
      ++clean;
      refreshes = 0;
    } else {
      ++refreshes;
    }
  }
  return clean;
}

TEST(CleanRefresh, EveryNthPage) {
  EXPECT_EQ(cleanPages(14, 15), 0);
  EXPECT_EQ(cleanPages(15, 15), 1);
  EXPECT_EQ(cleanPages(30, 15), 2);
  EXPECT_EQ(cleanPages(20, 5), 4);
}

TEST(CleanRefresh, EveryPage) { EXPECT_EQ(cleanPages(3, 1), 3); }

TEST(CleanRefresh, NeverOnPages) { EXPECT_EQ(cleanPages(1000, NEVER), 0); }

TEST(CleanRefresh, NewScreenAfterEnoughRefreshes) {
  EXPECT_FALSE(mono::screenStartsClean(mono::CLEAN_AFTER_REFRESHES - 1, 15, false));
  EXPECT_TRUE(mono::screenStartsClean(mono::CLEAN_AFTER_REFRESHES, 15, false));
  // The setting is in pages; in menus only Never counts.
  EXPECT_FALSE(mono::screenStartsClean(5, 1, false));
  EXPECT_TRUE(mono::screenStartsClean(mono::CLEAN_AFTER_REFRESHES, 30, false));
}

TEST(CleanRefresh, NewScreenAfterTheKeyboard) { EXPECT_TRUE(mono::screenStartsClean(0, 15, true)); }

TEST(CleanRefresh, NeverOnScreens) {
  EXPECT_FALSE(mono::screenStartsClean(1000, NEVER, false));
  EXPECT_FALSE(mono::screenStartsClean(1000, NEVER, true));
}

}  // namespace
