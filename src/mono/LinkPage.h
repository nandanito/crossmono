#pragma once

#include <atomic>
#include <cstdint>

namespace mono {

// The page of a book that a link opened. Only there the navigation bar has Back in place of Home (ADR 0017, addendum
// 2026-12-26). The reader's list of positions cannot tell: it keeps a position until Back is used, and after a link in
// a table of contents that would be the rest of the book.
class LinkPage {
 public:
  // A link was followed, and the next page that is drawn is its page. Called under RenderLock, together with the jump:
  // a page that is still being drawn would be taken for it.
  void opened() { state = State::Opening; }

  // The reader goes back. Called under RenderLock.
  void closed() { state = State::None; }

  // Called for each page that is drawn, under RenderLock. True on the link's page. Any other page ends it for good, so
  // turning back to the link's page does not bring it back. The end-of-book screen is not a page and does not end it.
  bool drawn(const int spineIndex, const int pageNumber) {
    if (state == State::Opening) {
      spine = spineIndex;
      page = pageNumber;
      state = State::Open;
    } else if (state == State::Open && (spine != spineIndex || page != pageNumber)) {
      state = State::None;
    }
    return state == State::Open;
  }

  // For the loop task, without the lock: false when there was a Back already, so that a second tap on the button, which
  // stays on the panel until the next page is drawn, does not go back twice.
  bool isOpen() const { return state != State::None; }

 private:
  enum class State : uint8_t { None, Opening, Open };
  std::atomic<State> state{State::None};
  int spine = 0;
  int page = 0;
};

}  // namespace mono
