#pragma once

#include <climits>

class GfxRenderer;

// When to remove the traces that fast refreshes leave on the PaperMono's panel (ADR 0017, addendum 2026-12-25). It
// takes a clean refresh (HalDisplay.cpp), which flashes, so only the moments below ask for one. On other boards every
// function here does nothing.
namespace mono {

// In menus, a new screen starts clean after this many fast refreshes.
constexpr int CLEAN_AFTER_REFRESHES = 15;

// `refreshes` is the number of fast ones since the last clean one, `every` the setting Refresh Frequency in pages, with
// INT_MAX for Never.
constexpr bool pageStartsClean(const int refreshes, const int every) { return refreshes + 1 >= every; }
constexpr bool screenStartsClean(const int refreshes, const int every, const bool afterKeyboard) {
  return every != INT_MAX && (afterKeyboard || refreshes >= CLEAN_AFTER_REFRESHES);
}

// Called under RenderLock, before a screen is drawn, and right before a page of a book is. The next refresh is then a
// clean one if it is time for it.
void beginScreenFrame(const GfxRenderer& renderer, bool newScreen);
void beginPageFrame(const GfxRenderer& renderer);

// The keyboard leaves the strongest traces: the next screen starts clean. Called under RenderLock.
void keyboardClosed();

// The user asks for it: the next refresh is a clean one. Takes the RenderLock.
void cleanNextRefresh(const GfxRenderer& renderer);

// The sleep screen stays for hours, and one clean refresh leaves traces of a picture that stood for minutes. So the
// blank frame before it is refreshed cleanly this many times, whatever the setting says.
constexpr int CLEANS_BEFORE_SLEEP = 4;

// Called with the blank frame drawn and not yet displayed: does all but the last, which is the next refresh. Takes the
// RenderLock.
void cleanForSleep(const GfxRenderer& renderer);

}  // namespace mono
