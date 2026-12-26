#include <gtest/gtest.h>

#include "mono/LinkPage.h"

namespace {

using mono::LinkPage;

TEST(LinkPage, NoPageBeforeALink) {
  LinkPage link;
  EXPECT_FALSE(link.isOpen());
  EXPECT_FALSE(link.drawn(0, 1));
}

TEST(LinkPage, IsTheFirstPageDrawnAfterTheLink) {
  LinkPage link;
  link.drawn(2, 7);
  link.opened();
  EXPECT_TRUE(link.isOpen());
  EXPECT_TRUE(link.drawn(5, 3));
}

TEST(LinkPage, StaysWhenThePageIsDrawnAgain) {
  // One page is drawn in several passes, and again after a menu or the control center.
  LinkPage link;
  link.opened();
  for (int i = 0; i < 4; ++i) EXPECT_TRUE(link.drawn(5, 3));
  EXPECT_TRUE(link.isOpen());
}

TEST(LinkPage, EndsWithAPageTurnForGood) {
  LinkPage link;
  link.opened();
  link.drawn(5, 3);
  EXPECT_FALSE(link.drawn(5, 4));
  EXPECT_FALSE(link.isOpen());
  EXPECT_FALSE(link.drawn(5, 3));
}

TEST(LinkPage, EndsWithTheSamePageNumberOfAnotherChapter) {
  LinkPage link;
  link.opened();
  link.drawn(5, 3);
  EXPECT_FALSE(link.drawn(6, 3));
}

TEST(LinkPage, EndsWithBackEvenOnTheSamePage) {
  // A link to the page that it is on: Back opens that page again.
  LinkPage link;
  link.opened();
  link.drawn(5, 3);
  link.closed();
  EXPECT_FALSE(link.isOpen());
  EXPECT_FALSE(link.drawn(5, 3));
}

TEST(LinkPage, ALinkOnTheLinksPageMovesIt) {
  LinkPage link;
  link.opened();
  link.drawn(5, 3);
  link.opened();
  EXPECT_TRUE(link.drawn(9, 1));
  EXPECT_FALSE(link.drawn(5, 3));
}

}  // namespace
