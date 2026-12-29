# Hardware test checklist

Run this before every release candidate and every final release, with a build of the commit that will be tagged.
Copy the list into the release PR or issue and tick each item. Write down what failed and on which model.

- Version tested:
- Model: PaperMono (full) / PaperMono-Lite
- Tester:
- Date:

## Install

- [ ] Full flash of `crossmono-<version>-papermono-full.bin` at 0x0 from the web flasher (Chrome or Edge).
- [ ] Full flash with the esptool command from the install docs.
- [ ] First boot after a full flash shows the CrossMono boot screen and reaches Home.
- [ ] About shows the CrossMono version, the CrossPoint base and the SDK commit.
- [ ] Model detected correctly (About). Override setting switches it, and Auto restores detection.
- [ ] Going back to CrossPoint (final releases; once before `0.1.0`, then when the install path changes). Install
      CrossPoint with its web installer (https://crosspointreader.com/install, M5PaperMono, stable release) on a
      device fresh from a CrossMono full flash, note which firmware boots, and write the result into
      [install.md](install.md#going-back-to-crosspoint). Then install CrossMono again with a full flash. On the
      PaperMono that installer rewrites the bootloader, the partition table, NVS and otadata (checked on
      2026-11-07), so a device that has updated over Wi-Fi (CrossMono on the second app slot) needs no run of its
      own; test that case too if CrossPoint's installer changes.

## Storage

- [ ] SD card formatted MBR/FAT32 mounts; books open.
- [ ] SD card formatted GPT is refused with a clear message (not a crash).
- [ ] USB drive mode: the card appears on a computer; files copied there open on the device afterwards.

## Navigation (touch and keys)

Every screen must be possible to leave.

- [ ] Home, file browser, settings, reader: Back works (header button or left-edge swipe).
- [ ] Reader: bottom-edge swipe up goes Home.
- [ ] Reader: centre tap opens the reader menu; its Go Home entry works.
- [ ] Top-edge swipe or status-bar tap opens the frontlight Control Center.
- [ ] Full-screen messages and storage-exclusive screens (USB drive, firmware update) can be left.
- [ ] Side keys: short press turns pages / moves the selection; hold (about 650 ms) gives Back / Confirm.
- [ ] Both side keys held (about 650 ms) go Home from the reader, the file browser, settings and a Wi-Fi screen,
      like the bottom-edge swipe. The frontlight panel and the list-style reader menu close instead; the toolbar
      reader menu (the default with touch) goes Home. On Home they do nothing. Letting go of the keys one after
      the other, quickly or after a second, moves no selection and opens nothing on Home. With Power button →
      Short click set to Bookmark, the chord goes Home and adds no bookmark. While USB drive mode waits for the computer,
      the chord leaves it; once the computer has the card, nothing happens.
- [ ] Tilt page turn: Settings → Controls → Tilt Page Turn = Normal. In the reader, a quick flick of the device turns
      a page forward or back, in portrait and in landscape. Inverted swaps the two directions; Off stops it. The
      setting is listed only when the motion sensor was found at boot.
- [ ] In a book turned to landscape, rename a bookmark: the text field is free of the letter keyboard and of the symbols
      keyboard, a tap in the text moves the cursor, also in the second line of a long name, and every key of the lowest
      row works.

## Power

- [ ] Power-button click with the default setting puts the device to sleep (shutdown).
- [ ] Power-button click with each alternative binding (Bookmark, Sync, Reader menu, Page turn, Force refresh)
      does that action, and auto-sleep still powers the device off.
- [ ] File Transfer with the server running (hotspot or a joined network): a click sleeps the device; set to
      Refresh Screen, the screen flashes and traces of older screens are gone. A click during an upload from the
      browser sleeps the device at once, and after wake the unfinished file is not on the card. Holding both side keys
      and Back still leave the screen (GitHub #25).
- [ ] Settings → Controls → Power button → Short click = Confirm, Double click = Ignore: a click during a font download
      (Settings → Reader → Manage Fonts), in the middle of the progress bar, does nothing, and the message after the
      download stays until a new click. The button is read at most four times a second, so a click right at the start
      or the end of the bar can still count as Confirm on the next screen. With Short click = Ignore, a click in the
      middle of the bar puts the device to sleep after the download.
- [ ] Start a font upload from the web page's Fonts tab (it goes over plain HTTP; a file of some MB), and hold both
      side keys while it runs: the device goes Home, and the unfinished font is not in the list. The same with
      `curl -F "file=@book.epub" "http://crossmono.local/upload?path=/"`.
- [ ] Wake from sleep returns to the same book and page.
- [ ] Touch works after every wake: five times, click the power button to sleep, wait about 15 s, click to wake,
      tap. Home must not show the four key hints at the bottom, which appear when the firmware found no touch
      controller (GitHub #4).
- [ ] A hold of the power button for about 3-4 s still enters download mode (PMIC behaviour, needed for
      recovery): the device shows up on USB and `esptool ... --before no-reset chip-id` answers. A much longer
      hold (6-8 s in the 0.2.1-rc.1 test) turned the device off instead.

## Display and light

- [ ] With Settings → Display → Refresh Frequency = 5 pages, the screen flashes on about every fifth page, also in a book
      with pictures, and the text looks the same after it. With Never, there is no flash on page turns, in menus or after
      the keyboard. Moving the brightness slider and changing pictures in the image viewer never flash.
- [ ] Type a few letters on the keyboard, then go Back: one flash, and no traces of the keyboard.
- [ ] Sleep with a book cover as the sleep screen, after some flashes: 15 minutes later the background is as white as at
      first. A refresh that pushes white pixels to white again made it grey (2026-12-25).
- [ ] Turn 15 pages in night mode, switch it off in the control center and close it: the page flashes. In a development
      build, the serial log shows `gray=1 full=1` for it and no `forced=1`.
- [ ] Covers and the sleep screen show grey correctly.
- [ ] With the sleep screen set to Dark (the default) or Light, it shows the CrossMono logo and name. Leave Home on the
      screen for three minutes first: the screen flashes four times, and no traces of Home stay behind the logo, also with
      Refresh Frequency = Never. Quick Resume does not flash.
- [ ] Frontlight on, off and brightness steps.

## Battery

- [ ] Battery percentage is plausible, and changes while charging over USB.

## Network and update

- [ ] Wi-Fi connects; the web UI opens and shows the CrossMono header, footer, tab title and icon.
- [ ] The web UI opens at `http://crossmono.local/` on a joined network and in hotspot mode; the screen shows that
      address and its QR code. The hotspot is listed as `CrossMono-Reader`, and the router lists the device as
      `CrossMono-Reader-…`.
- [ ] Calibre Connect: Calibre finds the device and sends a book.
- [ ] Settings → Reader → Manage Fonts lists the fonts and downloads one. The list and the font come from GitHub,
      like updates.
- [ ] OTA from the previous release to this one (for a final release; a candidate is installed by hand first, then
      reaches devices through Release Candidates after the site run). 0.1.0 and
      0.2.0-rc.1 cannot update over Wi-Fi ([ADR 0015](decisions/0015-sdk-pin-ahead-of-a-release.md)): start from a
      later version.
- [ ] Release Candidates (Settings → System, from 0.2.2): Off, Check for Updates reads GitHub's latest release; On,
      it reads `https://crossmono.github.io/ota/candidate.json`. A development build's serial log names the address
      (`[OTA] Release from ...`). For a final release: with the setting on, a device on its candidate is offered the
      final release from the channel after the site run ([RELEASING.md](../RELEASING.md#3-final-release)).
- [ ] After OTA, settings and reading progress are kept.

## Model-specific

- [ ] PaperMono (full): the boot log line `[MONO] Model probe: NFC 0x2? -> PaperMono in <n> ms; radio pins low (...)`
      shows identity type 5 (0x29 to 0x2F) and the radio pins low: IOE1 out bits 1, 3 and 9 (IO2, IO4, IO10) clear and
      the same bits set in mode; PM1 out bit 2 clear and mode bit 2 set.
- [ ] PaperMono-Lite: the boot probe finds no NFC (`NFC none -> PaperMono-Lite`), and nothing hangs or resets.
      Without a Lite, write "Lite: untested" in the record and in the release notes
      ([ADR 0013](decisions/0013-lite-untested-at-0-1-0.md)).

## Added by later milestones

Add a section here when a milestone adds a feature (NFC, LoRa, microphone).

### Cues (0.2.0)

LED cues are awake-only: the LED cannot light while the device sleeps.

- [ ] After a boot, the LED is off.
- [ ] Serial log while each cue lights once (blue, green, red with the low-battery test build): no
      `Cues: LED read-back ... wrote ...` line. That line means a leg does not read back as written, and the LED
      would be retried on every pass.
- [ ] Wi-Fi on (join a network, the hotspot, or Check for Updates): blue on. Leave the Wi-Fi screen: blue off.
- [ ] USB drive mode: green on, also once the computer has the card. Leave it: green off.
- [ ] At 10 % or below, on battery: a short red flash every 30 s, and one double beep per boot when Sound is not
      Off. The first flash comes about 30 s after the level is reached, because one reading alone does not start the
      cue. Plug in USB: the flashes stop within a second or two. To test on a charged battery, build locally with
      `build_src_flags = -DCROSSMONO_LOW_BATTERY_PERCENT=95` in a `platformio.local.ini` environment that extends
      `env:papermono`; the cue then starts at 95 % and stops at 98 %. After USB has been plugged in, the flashes come
      back only once the level is low again, which can take several minutes: the PaperMono's level comes from the
      battery voltage, which stays high for a while after charging.
- [ ] Settings → Controls → Sound = Alerts + Keys: a short click on each key press and each tap. Alerts: no click.
      Off: silence.
- [ ] Alerts + Keys: open a large book from the file browser, start a Wi-Fi scan, and save a setting. The click stays
      short; a long tone means the buzzer waits for the main loop.
- [ ] Low-battery test build: read a chapter with page turns for two minutes. A flash may come late during a page
      refresh, but no 30 s period passes without one.
- [ ] Settings → System → LED Cues = Off: nothing lights, whatever the state. On again: the current cue shows.
- [ ] Sleep while blue or green is on: the LED goes off with the sleep screen. Wake: the cues come back.
- [ ] Night check: frontlight on, LED Cues Off, read a chapter: nothing lights or blinks.
- [ ] Holding both keys to go Home with Sound = Alerts + Keys: at most a click or two, no beep sequence.

### Interface (0.3.0)

In Portrait with the CrossMono theme, unless an item says otherwise. The settings are on the SD card in
`.crosspoint/settings.json`; Home → File Transfer → USB Drive shows the card on a computer. Keep a copy of the file before the
first three items and put it back after them.

- [ ] No settings file (rename it on the card): the device starts with the CrossMono theme, with the navigation bar and the
      model name on Home.
- [ ] A settings file from 0.2.2 or older (no `readerNavBar` in it): the first start switches to the CrossMono theme, and all
      other settings are as before. The serial log of a development build says so once
      (`Settings from before the CrossMono theme`).
- [ ] After that, UI Theme = Lyra (Settings → Display): no bar anywhere, also after a restart. Back to CrossMono.
- [ ] The bar shows, from left to right: Home: Resume, the model name, control center. Settings, a list, a popup: Back,
      Home, control center. File browser at the top folder and Library: Home, empty, control center. A running
      download: Cancel, Home, empty. File Transfer with the server running: Exit, Home, empty. On five of these screens,
      each button does what it says at the first tap.
- [ ] Settings → System → Model = PaperMono-Lite: Home shows "PaperMono-Lite" at once, in full. Back to Auto.
- [ ] A tap on the bar never selects the row above it and never turns a page; a tap just above it does.
- [ ] The control center opened from the bar closes with a tap below it, and the bar works again right after: on Home, in
      Settings, in the image viewer and in a book.
- [ ] Keyboard: every key of the lowest row works, also at its lower edge, and Back in the bar leaves the keyboard.
- [ ] A book that was open before the update: the chapter is laid out again once, and the page starts at the same place or
      shows the same sentence. Below the status bar, the bar has Home, Menu and control center, and hides no line of
      text.
- [ ] Both reader menu styles (Settings → Reader → Reader Menu Style): Menu opens the menu. In the toolbar, the tools at the
      bottom open, never Home or the control center. After it closes, the bar works.
- [ ] A page that a link or a footnote opened: Back in place of Home. It returns to the link, once, also on two quick taps.
      After a page turn, Home is back.
- [ ] Text selection in the last line of a page and the footnote picker: the bar has Back, and no line is hidden.
- [ ] Settings → Reader → Navigation Bar in Reader off: the page has its full height and no bar. On again.
- [ ] A book in each landscape orientation and upside down: no bar and no empty strip. An XTC book, if there is one: no bar.
- [ ] Night mode in a book: the bar is white on black, and Menu works.
- [ ] Edge swipes, the arrow in the header, both side keys and the two-key Home work as before.
