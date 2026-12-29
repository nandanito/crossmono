# 0017. The navigation bar is the CrossMono theme's hint strip

- Status: Accepted
- Date: 2026-12-24

Settles the details that [0007](0007-ui.md) left open: the theme, the navigation bar and where grey is used. Also
settles how the model badge of [0012](0012-boot-model-probe.md) and [0014](0014-cues-and-keys.md) looks. Line
references are at `main` `793763b7`: CrossPoint base `67cd59b8` (2.1.0), FreeInk SDK `f588436f`.

## Context

[0007](0007-ui.md) chose a 1-bit interface, a theme of our own, a visible navigation bar "based on the SDK's
`gesture-bar`", and grey only on hero surfaces. Reading the code for 0.3.0 changed two assumptions.

**`gesture-bar` draws a bar, it does not navigate.** `fui::gestureBar`
(`freeink-sdk/libs/ui/FreeInkUI/include/components/bars/gesture-bar.h:32`) puts three buttons into a rectangle and
registers their touch areas on the frame it draws in. CrossPoint's themes draw FreeInkUI parts on a frame that drops
those areas (`src/components/themes/BaseTheme.cpp:430`). So the SDK gives us the pixels, and the taps are our work.

**CrossPoint already has the two parts a bar needs.**

- *A place.* Lists, popups and sub-screens call `GUI.drawButtonHints(...)` with the labels of the four front buttons:
  58 calls in 35 files. It is a virtual method of the theme. On a touch board every theme returns at once
  (`BaseTheme.cpp:214`), and `UITheme::getMetrics()` sets the height of the strip to 0
  (`src/components/UITheme.cpp:80-85`).
- *A way to make a drawn control tappable.* The header's back arrow records its rectangle when it is drawn
  (`src/components/HeaderBackTapTarget.h`), and `MappedInputManager` turns a tap there into Back
  (`src/MappedInputManager.cpp:282`, `:424`).

**Where a user gets stuck today.** The only visible way out is the back arrow on screens with a title. The reading page
has none: Home is a swipe up from the bottom edge, and the menu is an unmarked tap in the middle of the page
(`src/activities/reader/ReaderUtils.h:159-171`).

**CrossPoint after 2.1.0.** We read CrossPoint's `develop` at `1967e86b` (36 commits after 2.1.0) before writing this
record. We do not merge it during 0.3.0. Nothing in it changes a decision below:

| Commit | What it does | For us |
|---|---|---|
| `54548008` | Slides along the left and right edge set the light while reading; off by default | A slide must start outside the bottom 14 % (112 px), so never on the bar (40 px). When a slide ends, its contact is dropped, so it cannot tap the bar |
| `36156d4a` | Links and footnotes in the reader menu can be chosen by touch | Closes one gap in the table of exits below, at the next sync. Its taps go through `wasScreenTapped()`, which will leave out the bar |
| `68414b15` | The title in the reader's status bar no longer overlaps its neighbours | Only moves the title sideways, inside `drawStatusBar()`. The bar is drawn below it |
| `1ecda606` | The next page is prepared while the page turn refreshes | Not compiled for the PaperMono. Where it is, the status bar is still drawn fresh for each page, and the bar with it |
| `9424a2d6` | List screens take their margins from two shared functions | Both read the theme's strip height, which is what the bar uses. Supports the design |
| `54548008`, `48e75bb2`, `59f98126`, `53d6f895` | Clip selection is no longer a reader screen; the settings list is a table; unused theme fields are gone; strings are dropped per board by `#if` | Rules for our code, under Consequences |

## Options considered

The theme:

1. **Edit CrossPoint's Lyra theme.** Our look would live in files that CrossPoint rewrote twice in 2.1.0.
2. **A theme from scratch.** Every list, popup and Home layout would be ours to maintain, for a look nobody asked for.
3. **Our own class, derived from Lyra** (chosen). It is in our files, and it inherits every fix made to Lyra.

The bar:

1. **A FreeInkUI bar on each screen, with the SDK's own touch routing.** An edit in 35 files.
2. **The strip of every theme.** One line in each of CrossPoint's three `drawButtonHints` methods. The bar would not
   depend on the theme setting, but CrossPoint's themes would no longer be CrossPoint's.
3. **The strip of the CrossMono theme** (chosen). No edit in CrossPoint's theme files. A user who prefers CrossPoint's
   gestures picks one of its themes.

The reading page:

1. **A small menu mark in the status bar.** Costs no space, but it is a second kind of control, and it needs an edit in
   CrossPoint's `drawStatusBar()`.
2. **The same bar below the status bar, with a setting to hide it** (chosen).

## Decision

### Theme

- `mono::MonoTheme` in `src/mono/theme/`, derived from `LyraTheme`. Its metrics are a copy of Lyra's with our changes
  on top, as `Lyra3CoversTheme.h` does, because Lyra's drawing code reads its own constants.
- In 0.3.0 it is Lyra's layout plus the bar and the badge. Changes to type, spacing or covers come later, one at a time,
  after a look at the device.
- It is the default on the PaperMono. A device that updates is switched to it once, because the old choice is saved in
  its settings and nothing would change otherwise. Someone who then goes back to Lyra stays on Lyra.

### Navigation bar

- A strip of 40 px at the bottom, in Portrait. That is Lyra's own strip height, so every layout is one that CrossPoint
  already ships on 480 x 800 boards with keys.
- Three slots:

  | Screen | Left | Centre | Right |
  |---|---|---|---|
  | Any screen with a hint strip | The screen's own Back label ("Back", "Cancel"), if it has one | Home | Control center |
  | A screen whose Back label is already "Home" (file browser at the top folder, Library) | Home | empty | Control center |
  | Home | "Resume", if there is a book to resume | Model name, as a label | Control center |
  | Reading page | Home | Menu | Control center |

- Drawn with `gestureBar` if the stack budget allows it, otherwise with three FreeInkUI buttons. In a grey pass the
  strip is cleared and not drawn, as Lyra does (`src/components/themes/lyra/LyraTheme.cpp:129-137`).
- Taps are routed like the header's back arrow. The bar records what it drew, together with the number of the screen it
  belongs to (`ActivityManager::visit()`), so a bar from the previous screen can never be tapped. A tap on the strip is
  never also a tap on the row or the page above it.
- The slots follow from what the screen draws. The bar does not ask `isReaderActivity()`: sub-screens of the reader
  answer it differently, and CrossPoint is changing those answers.
- The bar only adds tap targets. The edge swipes, the back arrow, the keys and the two-key Home stay as they are. A
  swipe up that starts on the bar still goes Home. The keys cannot move onto the bar, and do not need to: Up, Down,
  Back, Confirm and Home all work from them.

### Reading page

- The same bar, below the status bar, for EPUB, TXT and Markdown books. A setting, **Navigation Bar in Reader**, hides
  it; it is on by default. It takes 40 of 800 px, about a line and a half of text.
- While the toolbar menu is open the bar is off, because the menu covers it.
- No bar in the three rotated orientations, and none on XTC pages, which are fixed full-screen images. Neither loses any
  space.

### Model badge

The centre slot of the bar on Home shows "PaperMono" or "PaperMono-Lite", as a label without a button. The Home button
has no use there, the place is the same under every Home layout, and `HomeActivity.cpp` needs no edit for it. About
keeps the longer form with "(detected)" or "(manual)".

### Grey

"Grey only on hero surfaces" is a limit, not a task: the CrossMono interface adds no grey refresh anywhere.

| Surface | 0.3.0 | Why |
|---|---|---|
| Lists, settings, popups, header, bar | 1-bit. Lyra's dither patterns stay; they are 1-bit too | Fast, no grey refresh |
| Cover on Home | 1-bit thumbnail, as now (`lib/Epub/Epub.cpp:1099`) | A grey cover would need a grey refresh on each return to Home |
| Covers and images in a book, image viewer | Grey, as in CrossPoint | Already there |
| Sleep screen with a cover or a custom image | Grey, as in CrossPoint | Already there |
| Boot screen and default sleep screen (our logo) | 1-bit | Line art |
| About | 1-bit | Text only |

This replaces "book covers, the sleep screen and About" in 0007. A grey cover on Home is a later experiment, after
measuring its refresh time and ghosting on the device.

### Screens and their exits

| Screen or state without a visible exit in 2.1.0 | In 0.3.0 |
|---|---|
| Reading page (EPUB, TXT, Markdown) | Bar: Home and Menu |
| Bookmarks, chapter list of an XTC book, footnotes, text selection, image viewer, crash report | Bar: Back and Home, with no edit in those screens |
| Control center | Exception. It opens from the bar and closes with a tap below it, a swipe up or Back. It has no Close button |
| XTC page | Exception. A tap in the middle opens the chapter list, if the file has chapters; otherwise a swipe or the keys |
| Rotated reading | Exception. A swipe or the keys |
| "SD card error" at boot (`src/main.cpp:780`) | Exception. The screen takes no input at all |
| Busy states: dictionary lookup, installing an update, syncing, connecting to Wi-Fi, USB drive while the computer has the card | No exit, on purpose: they end by themselves, or leaving would do damage |

Footnotes still cannot be *chosen* by touch in 0.3.0 (`EpubReaderFootnoteSelectActivity.cpp`); CrossPoint fixed that in
`36156d4a`. The control center, the XTC page and the SD card error are reported to CrossPoint.

## Consequences

- **Books are indexed again once.** The height of the page is part of the key of the chapter cache
  (`lib/Epub/Epub/Section.cpp:241-250`). So each chapter is laid out again on its first visit after the update, and
  after a change of the theme or the reader setting. The reading position is kept. The release notes say so.
- **Seams.** The planned rows are in [upstream-sync.md](../upstream-sync.md#seams-upstream-files-we-edit). The largest
  are five hooks in `MappedInputManager.cpp`, and five lines in `EpubReaderActivity.cpp`, a file of 3,700 lines that
  CrossPoint changes in every release.
- **Rules for our code, so that the next sync is small:**
  - Copy Lyra's metrics as a whole and change single fields. `59f98126` removes five `ThemeMetrics` fields, so a full
    list of fields would not compile.
  - Guard with `#if FREEINK_DEVICE_PAPERMONO`, not `#ifdef`: the flag is always defined, as 0 or 1. Since `53d6f895`
    the string generator reads these conditions too, and leaves out the strings of a disabled block.
  - The list of theme names moves from `SettingsList.h` to a table in `SettingsList.cpp` (`48e75bb2`).
- **The risk is the tap routing.** A stale or missing record gives a tap on the wrong screen or a dead bar. The rule for
  which slot shows what is a pure function with host tests; the routing is tested on the device, screen by screen.
- **A theme decides about navigation.** With one of CrossPoint's themes there is no bar and no badge. The README and the
  theme setting's documentation say so.
- If CrossPoint moves its themes to the SD card, the bar needs a new home. Its branch for that
  (`feat-sd-theme-system`) has not changed since June 2026.

## Sources

- The files and lines above, at `793763b7`
- CrossPoint `develop` at `1967e86b`, read on 2026-12-24: `git log 67cd59b8..1967e86b`
- FreeInk SDK `f588436f`: `gesture-bar.h`, `FreeInkUICore.h:235-267` (edge swipes)
- The 0.3.0 plan, approved by Nandan on 2026-12-16

## Addendum 2026-12-24: the bar without the reading page

Details from building the bar on all screens but the reading page. The decision stands; these replace the text above
where they differ.

- **Text selection and the footnote picker have no bar for now.** They draw over the page of the book, which is laid
  out for the full screen. With a bar, the last line of the text would be hidden, and in the rotated orientations 40 px
  of every page. They get their bar together with the reading page. Each needs one line (`mono::OverBookPage`).
- **Rotated screens reserve no strip.** They have no bar, and the space is needed: in landscape the screen is 480 px
  high, and with 40 px less the symbols keyboard would cover the text field. (Since the landscape keyboard fix of the same
  day its keys would shrink instead. Rotated screens still reserve no strip: they have no bar.)
- **No control-center slot on USB Drive and on busy screens.** USB Drive owns the SD card and blocks the control
  center. Downloads and the file server read touches in a loop of their own, which looks for Back and Home only. So a
  screen whose Back label is "Cancel" or "Exit" shows only that and Home.
- **The bar on the panel keeps its taps while its screen is drawn again.** The new bar replaces it as soon as it is
  drawn, like the rows of a list, or it ends with a frame that has none. Otherwise a tap on a visible button could
  reach the page below, for example turn a page.
- **The buttons are outlined, the model name is not,** so that the only label in the bar does not look like a button.
  The outlines are open at the bottom, like Lyra's hints: a line just above the edge of the screen disappears behind
  the case when the device is seen from below. The control center's sign is a set of sliders: a sun would promise a
  light switch, and the panel holds more than the light. A label that is wider than its slot switches the whole bar to
  the small font.
- **Hooks in `MappedInputManager.cpp`:** six, and one more for Menu on the reading page. The seams table in
  [upstream-sync.md](../upstream-sync.md#seams-upstream-files-we-edit) has the current list.
- **Home on the bar always goes Home.** The Home swipe can mean something else: in the reader's list menu it closes the
  menu. That stays, but the button does what it says.
- **JPEG and PNG pictures in the image viewer end above the bar.** A BMP keeps its size and goes under it, because it is
  dithered before it is scaled: a picture made for this screen would show patterns.
- **The image viewer draws its picture again after the control center closes.** CrossPoint left the control center on
  the screen, which the button in the bar makes easy to see. The fix applies to every theme.

## Addendum 2026-12-25: clean refreshes

Fast refreshes leave traces of older frames. CrossPoint removes them with a half refresh, which the SDK's PaperMono
driver treats as a fast one, so on this device they stayed until the next restart. A clean refresh flashes, so Nandan
decided when there is one:

- in a book, at the interval of Settings → Display → Refresh Frequency. It counts the refreshes since the last clean one,
  so after some time in menus the first one comes earlier;
- in menus after 15 fast refreshes, when the next screen opens; never while typing or scrolling;
- when the keyboard closes;
- on Refresh Screen and the refresh tile.

Never in Refresh Frequency turns the first three off. Everything else stays as it was, also where CrossPoint asks for a
half refresh: pictures, screenshots, the sleep screen. The rules are in `src/mono/CleanRefresh.h`.

**How.** The driver's full refresh looks free: 380 ms, like a fast one, and no flash. But it drives white pixels to white
again, and nothing balances that charge. In a test build with one on every new screen, a sleep cover was fine 40 seconds
into the sleep; at nine minutes its background was grey and showed the shapes of older screens. So a clean refresh uses
the driver's grey waveform, which drives every pixel both ways with a sum of zero (390 ms). The screen looks like a negative
for a moment. In the device test, a sleep cover after eight of them had not changed after 17 hours.

This is not the grey refresh that the table under Grey rules out: it shows no grey. Night mode has no clean refresh,
because the waveform is not available there.

## Addendum 2026-12-26: the bar on the reading page

Details from building it. The decision stands.

- **The setting is under Settings → Reader**, above Customise Status Bar, and not inside it: that screen's list has no
  place for a CrossMono entry without more edits.
- **Text selection and the footnote picker have the bar when the page has it**, in place of the first point of the
  addendum of 2026-12-24. With the setting off they have none, because the page is then laid out for the full screen.
- **The bar works with Touch controls while reading off.** That setting stops taps on the page. The edge swipes still work then,
  and a visible button that does nothing would look broken. The control center, where touch is turned on again, is one tap
  away.
- **During automatic page turning, the first tap on Menu stops the turning**, as a tap in the middle of the page does.
- **On the page that a link or a footnote opened, the left slot is Back in place of Home** (added after the device test of
  the bar, agreed with Nandan). It returns to where the link was; until then only the swipe from the left and the keys did
  that. It is there on that one page: after a page turn, Home is back, also when the reader turns back to the page. The
  reader itself remembers the way back until it is used, also over a restart, so after a link in a table of contents Back
  would otherwise replace Home for the rest of the book. The slot is also Home again after Back and when the book is opened
  again. The swipe and the keys still go back then, while there is a way back. The bar knows the page by its number: after
  a new layout of the text (for example another font size) it shows Home if the number has changed, and Back if not. The
  end-of-book screen has no number, so Back stays when the reader turns there from the link's page and back.
- **That Back is not the Back button** (`NavSlot::LinkBack`). In a book the Back button can also leave the book, to Home or
  to the file browser, by how long it is held and by the setting Short Back to File Browser. Back in the bar only goes
  back, once, and it stops automatic page turning. While the page behind it is drawn, the panel still shows Back, so Home
  takes only taps that begin when that page is on the panel. A second tap on Back does nothing.
- **While the toolbar menu is open the bar is covered, not gone.** The page is stored with the bar under the menu, so it
  is back when the menu closes. Only its taps are off, because the menu's own buttons are in the same place.
- **The reading position is kept through the new layout, but not the way back from a link.** After following a link, Back
  goes to a page number. If the layout changed in between, that number is from the old layout (`links.bin` holds no text
  position). This is CrossPoint's, and comes with every new layout, for example after a change of the font size. A rare
  second case: pictures with no character between them in the file, not even a line break, share one text position, and
  the book then opens at the last of them.
- **A page that cannot be read from the SD card shows an error without a bar.** The swipes and the keys leave it.

## Addendum 2026-12-27: clean refreshes before sleep

This replaces "the sleep screen" in the last sentence about half refreshes in the addendum of 2026-12-25. With Sleep Screen
on Light, traces of the last screen stayed on the panel for the whole sleep: the popup, the blank frame and the logo were
three fast refreshes.

- **Four clean refreshes before the sleep screens that replace the whole picture:** Dark, Light, Custom, Cover, Cover +
  Custom and None. They are done on the blank frame that CrossPoint draws between the popup and the picture. It takes about
  1.2 seconds longer than before, and the screen flashes four times. The picture itself is drawn as before, and the grey
  pass of a cover does not change.
- **Why four.** One was not enough. After Home had been on the screen for three minutes, it could still be read faintly
  behind the logo, on the evening of the test and the morning after. A picture that stands leaves more behind than one that
  is replaced after seconds. Nandan compared four ways on the device on 2026-12-27, each after three minutes of Home. The
  traces in his photos, measured with one clean refresh as 100, where an empty area gives 5: two clean refreshes 22, a
  black and a white one 18, four 11. None of the flashes disturbed him.
- **None for Quick Resume and the two transparent screens.** They keep the page on the panel on purpose. If a transparent
  screen finds no picture to lay over the page and shows our logo or the plain cover instead, there is none either.
- **Also with Refresh Frequency on Never.** Never is about flashes while the device is in use. The sleep screen stays for
  hours, and CrossPoint cleans it on other boards whatever the setting says. Nandan decided this on 2026-12-26.

## Addendum 2026-12-29: the default theme and the one-time switch

Details from building it. The decision stands. The rule is in `src/mono/theme/ThemeSwitch.h`.

- **How a device knows that it was not switched yet.** The setting Navigation Bar in Reader came with the theme. A settings
  file without it was written before the theme, so the device takes the CrossMono theme, whatever theme the file names,
  and saves both settings. There is no extra "already switched" setting.
- **When there is no settings file, or it cannot be read,** the device starts with the CrossMono theme and saves nothing.
  Otherwise one failed read would replace the user's settings with the defaults.
- **If the save fails, or the power is cut while the new file is written,** the file on the card still counts as older, and the
  next start switches again. One moment is not covered, here as in every save of the settings: between the two renames that
  put the new file in place there is only a backup, and CrossPoint does not look for it when it loads.
- **The switch comes again after CrossPoint, or a CrossMono older than 0.3.0, has saved its settings on the same card.** They
  write only the settings they know, so the mark is gone, and with it the choice of the CrossMono theme, which they do not
  know either.
  Someone who had chosen Lyra has to choose it again. A mark outside the settings file would prevent that, but a USB
  install erases the internal memory, and one more file on the card is not worth it for this case.
