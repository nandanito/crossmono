# Changelog

Notable changes to CrossMono. The format follows [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/);
version numbers follow [VERSIONING.md](VERSIONING.md).

Every tag, release candidates included, needs its own section, `## [<tag>] - YYYY-MM-DD`, with an **Upstream**
block. The release workflow uses that section as the release notes and stops without it. Use full URLs in a
section: the release page does not resolve links relative to the repository.

## [Unreleased]

### Upstream

- CrossPoint base: 2.1.0 (`67cd59b8`)
- FreeInk SDK: `f588436f`, the commit CrossPoint 2.1.0 pins.
- Changes in CrossPoint 2.1.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.1.0>

## [0.3.0-rc.1] - 2026-12-30

The release candidate for 0.3.0: CrossMono's own interface, a theme with a visible navigation bar (under Added). What
you see after the update:

- **The CrossMono theme is on**, whatever your theme was. The device switches to it once. To go back, choose Lyra or
  another theme under Settings → Display → UI Theme.
- **Each chapter is laid out again once**, the first time you open it, because the bar takes some room on the page. Your
  place in the book is kept.
- **The bar is there only in the upright orientation**, and not in XTC books.

This is a test build and may have bugs. The install page (<https://crossmono.github.io>) and Release Candidates offer it
once our own first checks of it have passed.

- **On 0.2.2:** turn on Settings → System → Release Candidates, then Check for Updates.
- **On 0.2.0, 0.2.1 or a release candidate since 0.2.0-rc.2:** update to 0.2.2 over Wi-Fi first, then do the same.
- **On 0.1.0 or 0.2.0-rc.1:** these cannot update over Wi-Fi. Install the test build from the install page or with
  esptool.

A USB install erases the Bluetooth pairings and the keys of protected books; books, settings and Wi-Fi networks on the SD
card stay. A test build that does not start can only be repaired with a USB install.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet. If you have a Lite, you can now follow
the test builds over Wi-Fi, too. Please tell us how it went in an issue
(<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Settings → Display → UI Theme → CrossMono: CrossMono's own theme, and the new default. It looks like Lyra and adds a
  navigation bar.
- A navigation bar at the bottom of the screen, with the CrossMono theme: the screen's own Back button (Back, Cancel,
  Exit, or Resume on Home), Home, and the control center. On Home, the middle shows which model the device is,
  PaperMono or PaperMono-Lite, in place of the Home button. The bar is on lists, settings, popups and sub-screens in
  the upright orientation. Swipes, the back arrow and the keys work as before.
- The navigation bar on the page of a book, below the status bar: Home, Menu (the reader menu) and the control center.
  On a page that a link or a footnote opened, Back takes the place of Home until the page is turned.
  Settings → Reader → Navigation Bar in Reader turns it off; then the page has its full height again. There is no bar in
  the rotated orientations and in XTC books. When the bar appears or goes away, for example after a change of the theme
  or of this setting, each chapter is laid out again the next time it is opened. The reading position is
  kept, but Back from a link that was followed before the change can end a few pages away.

### Changed

- The CrossMono theme is the default. A device that updates is switched to it once, whatever its theme was, so its books
  are laid out again once, too. To go back, choose Lyra or another theme under Settings → Display → UI Theme; that choice
  stays. If CrossPoint, or a CrossMono older than 0.3.0, saves its settings on the same SD card in between, the switch
  comes once more.

### Fixed

- Traces of older screens stayed on the panel, for example of the keyboard. A clean refresh now removes them, when the
  keyboard closes and now and then when a new screen opens. The screen flashes dark for a moment.
- Settings → Display → Refresh Frequency had no effect on the PaperMono. In a book, a clean refresh now comes at that
  interval. Never turns it off, also in menus and after the keyboard.
- Traces of the last screen stayed on the sleep screen for as long as the device slept. Going to sleep now cleans the panel
  first: the screen flashes four times, also with Refresh Frequency on Never. Not with Quick Resume and the transparent
  sleep screens, which keep the page on the panel.
- Refresh Screen on a click of the power button did nothing that could be seen. It now cleans the whole panel, like the
  refresh tile in the control center. In night mode there is no clean refresh.
- If the power went at the wrong moment while the settings were saved, the device started with the default settings, and
  the next change replaced the old ones for good. It now reads them from the backup on the SD card. The same goes for
  other data that is saved this way, for example Wi-Fi networks, recent books, OPDS servers, the KOReader login and
  bookmarks.
- After turning back from the end-of-book screen, the next jump to another chapter could end on its last page, for
  example to a chapter chosen in Contents, or Back from a footnote.
- The control center stayed on the screen after it was closed over a picture in the image viewer.
- With a book turned to landscape, the letter keyboard covered the text field, for example when renaming a bookmark.
- On the keyboard, a tap on the second line of a longer text could put the cursor in the first line.
- With Settings → Controls → Power button → Short click set to Confirm (and Double click left at Ignore), a click while
  the progress bar of a download was moving (OPDS Browser, Plugins, Manage Fonts) could act on the screen that came
  after it, for example start the download again. Such a click now does nothing. With Short click set to Ignore or
  Sleep, it still puts the device to sleep when the download has finished.

### Upstream

- CrossPoint base: 2.1.0 (`67cd59b8`)
- FreeInk SDK: `f588436f`, the commit CrossPoint 2.1.0 pins.
- Changes in CrossPoint 2.1.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.1.0>

## [0.2.2] - 2026-12-24

0.2.2 is CrossMono on CrossPoint 2.1.0, with two fixes and a new setting, Release Candidates (under Added, Changed
and Fixed). It is 0.2.2-rc.1 with no firmware change. Devices on 0.2.0, 0.2.1 or a release candidate since 0.2.0-rc.2
update over Wi-Fi: Settings → System → Check for Updates. Devices on 0.1.0 or 0.2.0-rc.1 cannot update over Wi-Fi:
install it from the install page (<https://crossmono.github.io>) or with esptool. A USB install erases the Bluetooth
pairings and the keys of protected books; books, settings and Wi-Fi networks on the SD card stay.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet. If you have a Lite, please tell
us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Settings → System → Release Candidates (Off by default): Check for Updates also offers test builds, for people who
  want to help test, and the final release after them. A test build that does not start can only be repaired with a
  USB install. Updates never offer an older version, so turning the setting off keeps the test build until the next
  release ([docs/install.md](https://github.com/nandanito/crossmono/blob/main/docs/install.md#updates)).

### Changed

- CrossMono is now based on CrossPoint 2.1.0 (under Upstream). CrossPoint's own changes are in its release notes.
- Touch after a wake or restart now relies on the FreeInk SDK's fix; CrossMono's own workaround is removed
  ([#4](https://github.com/nandanito/crossmono/issues/4)).
- Check for Updates compares versions in full: a release candidate is older than its release, and candidates are
  ordered by number. A development build is now offered the release with its own number.

### Fixed

- Check for Updates could rarely restart the device with "Required to lock TCPIP core functionality" right after
  Wi-Fi connected. CrossPoint 2.1.0 fixes it in the Arduino framework's name lookup.
- Holding both side keys now also goes Home, and stops the upload, while a file or font is sent to the device over
  plain HTTP (a script with `curl`, or a font upload from the web page). Before, the device ignored the keys until the
  upload had finished.

### Upstream

- CrossPoint base: 2.1.0 (`67cd59b8`)
- FreeInk SDK: `f588436f`, the commit CrossPoint 2.1.0 pins.
- Changes in CrossPoint 2.1.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.1.0>

## [0.2.2-rc.1] - 2026-12-22

The release candidate for 0.2.2: CrossMono on CrossPoint 2.1.0, with two fixes and a new setting, Release
Candidates (under Added, Changed and Fixed). Install it by hand from the install page's test build or with esptool.
Versions before 0.2.2 have no Release Candidates setting, so updates over Wi-Fi do not offer them this candidate. A
USB install erases the Bluetooth pairings and the keys of protected books; books, settings and Wi-Fi networks on the
SD card stay.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet. If you have a Lite, please tell
us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Settings → System → Release Candidates (Off by default): Check for Updates also offers test builds, for people who
  want to help test, and the final release after them. A test build that does not start can only be repaired with a
  USB install. Updates never offer an older version, so turning the setting off keeps the test build until the next
  release ([docs/install.md](https://github.com/nandanito/crossmono/blob/main/docs/install.md#updates)).

### Changed

- CrossMono is now based on CrossPoint 2.1.0 (under Upstream). CrossPoint's own changes are in its release notes.
- Touch after a wake or restart now relies on the FreeInk SDK's fix; CrossMono's own workaround is removed
  ([#4](https://github.com/nandanito/crossmono/issues/4)).
- Check for Updates compares versions in full: a release candidate is older than its release, and candidates are
  ordered by number. A development build is now offered the release with its own number.

### Fixed

- Check for Updates could rarely restart the device with "Required to lock TCPIP core functionality" right after
  Wi-Fi connected. CrossPoint 2.1.0 fixes it in the Arduino framework's name lookup.
- Holding both side keys now also goes Home, and stops the upload, while a file or font is sent to the device over
  plain HTTP (a script with `curl`, or a font upload from the web page). Before, the device ignored the keys until the
  upload had finished.

### Upstream

- CrossPoint base: 2.1.0 (`67cd59b8`)
- FreeInk SDK: `f588436f`, the commit CrossPoint 2.1.0 pins.
- Changes in CrossPoint 2.1.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.1.0>

## [0.2.1] - 2026-12-14

0.2.1 fixes one bug: the power button now works while File Transfer runs its server and during downloads (under
Fixed). It is 0.2.1-rc.1 with no firmware change. Devices on 0.2.0 update over Wi-Fi: Settings → System → Check for
Updates. Devices on 0.1.0 or 0.2.0-rc.1 cannot update over Wi-Fi: install it from the install page
(<https://crossmono.github.io>) or with esptool. A USB install erases the Bluetooth pairings and the keys of
protected books; books, settings and Wi-Fi networks on the SD card stay.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet. If you have a Lite, please tell
us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Fixed

- A click on the power button usually did nothing while File Transfer ran its server, so the device could not be
  put to sleep from that screen. The same was true with Short Power Button Click set to Refresh Screen or Confirm,
  and during downloads in the OPDS Browser, Plugins and Manage Fonts. Clicks work on these screens now. During a
  download, a click acts when the download has finished. During an upload from the browser, a click acts at once;
  if it puts the device to sleep, the upload stops and the unfinished file is deleted
  ([#25](https://github.com/nandanito/crossmono/issues/25)).

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `6a208c0`, ahead of the base's `5e94fe7`. It is the commit CrossPoint `develop` pins. For the
  PaperMono it also brings the SDK's touch bring-up fix (CrossMono's own fix for #4 stays until the next sync), a
  Bluetooth connect fix, and no repeated request after connecting.
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>
- Not merged yet: CrossPoint 2.1.0rc (2026-11-25). 0.2.1 carries one fix only; the merge comes in a later
  release.

## [0.2.1-rc.1] - 2026-12-14

The release candidate for 0.2.1, which fixes one bug: the power button now works while File Transfer runs its
server and during downloads (under Fixed). Install it by hand from the install page's test build or with esptool;
updates over Wi-Fi do not offer release candidates. A USB install erases the Bluetooth pairings and the keys of
protected books; books, settings and Wi-Fi networks on the SD card stay.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet.

### Fixed

- A click on the power button usually did nothing while File Transfer ran its server, so the device could not be
  put to sleep from that screen. The same was true with Short Power Button Click set to Refresh Screen or Confirm,
  and during downloads in the OPDS Browser, Plugins and Manage Fonts. Clicks work on these screens now. During a
  download, a click acts when the download has finished. During an upload from the browser, a click acts at once;
  if it puts the device to sleep, the upload stops and the unfinished file is deleted
  ([#25](https://github.com/nandanito/crossmono/issues/25)).

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `6a208c0`, ahead of the base's `5e94fe7`. It is the commit CrossPoint `develop` pins. For the
  PaperMono it also brings the SDK's touch bring-up fix (CrossMono's own fix for #4 stays until the next sync), a
  Bluetooth connect fix, and no repeated request after connecting.
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>
- Not merged yet: CrossPoint 2.1.0rc (2026-11-25). 0.2.1 carries one fix only; the merge comes in a later
  release.

## [0.2.0] - 2026-11-12

CrossMono works from the keys and tells you what it is doing. 0.2.0 is 0.2.0-rc.2 with no firmware change.

**Coming from 0.1.0:** install 0.2.0 over USB, from the install page (<https://crossmono.github.io>) or with esptool.
An update over Wi-Fi from 0.1.0 fails, because GitHub changed its download answers after 0.1.0 came out (under
Fixed). A USB install erases the Bluetooth pairings and the keys of protected books; books, settings and Wi-Fi
networks on the SD card stay. From 0.2.0 on, updates over Wi-Fi work again. Bluetooth page turners have not been
tested with this version's FreeInk SDK yet.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet, because we do not have one. It has
the same keys, LED and buzzer, so the new features should work on it. If you have a Lite, save a backup of the flash
before you install (<https://github.com/nandanito/crossmono/blob/main/docs/install.md#coming-from-m5stacks-firmware>),
and please tell us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Holding both side keys goes Home from any screen
  ([#5](https://github.com/nandanito/crossmono/issues/5)).
- LED and sound cues: the LED is blue while Wi-Fi is on, green in USB drive mode, and flashes red every 30 s on
  battery at 10 % or below. With Sound at Alerts or Alerts + Keys, the device beeps twice the first time the battery
  gets low after each start; at Alerts + Keys it also clicks for each key press and tap. Settings → System → LED
  Cues (On by default) and Settings → Controls → Sound (Off, Alerts, Alerts + Keys; Off by default).

### Changed

- Holding both side keys no longer puts the device to sleep. The power button still does.
- The device's network names are CrossMono's: the web interface and Calibre Connect answer at
  `http://crossmono.local/` instead of `crosspoint.local`, the hotspot is `CrossMono-Reader`, and routers list
  `CrossMono-Reader-…` ([#16](https://github.com/nandanito/crossmono/issues/16)). Bookmarks to
  `crosspoint.local` need the new address.

### Fixed

- Updates over Wi-Fi ended with "Update Failed" since GitHub made a header in its download answers longer than the
  FreeInk SDK could read. Font downloads (Settings → Reader → Manage Fonts) use the same kind of GitHub link and get
  the same fix. The fix is in the FreeInk SDK, which is now at `6a208c0`
  (<https://github.com/nandanito/crossmono/blob/main/docs/decisions/0015-sdk-pin-ahead-of-a-release.md>). Devices on
  0.1.0 or 0.2.0-rc.1 cannot get this fix over Wi-Fi: install the new version from the install page
  (<https://crossmono.github.io>) or with esptool.

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `6a208c0`, ahead of the base's `5e94fe7`. It is the commit CrossPoint `develop` pins. For the
  PaperMono it also brings the SDK's touch bring-up fix (CrossMono's own fix for #4 stays until the next sync), a
  Bluetooth connect fix, and no repeated request after connecting.
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>

## [0.2.0-rc.2] - 2026-11-11

The second release candidate for 0.2.0. It is 0.2.0-rc.1 with a newer FreeInk SDK; the main fix is that updates over
Wi-Fi and font downloads work again (under Fixed). Install it over USB, from the install page's test build or with
esptool; updates over Wi-Fi do not offer release candidates, and 0.1.0 and 0.2.0-rc.1 cannot update over Wi-Fi at
all. A USB install erases the Bluetooth pairings and the keys of protected books; books, settings and Wi-Fi networks
on the SD card stay. Bluetooth page turners have not been tested with this version's FreeInk SDK yet.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet, because we do not have one. It has
the same keys, LED and buzzer, so the new features should work on it. If you have a Lite, save a backup of the flash
before you install (<https://github.com/nandanito/crossmono/blob/main/docs/install.md#coming-from-m5stacks-firmware>),
and please tell us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Holding both side keys goes Home from any screen
  ([#5](https://github.com/nandanito/crossmono/issues/5)).
- LED and sound cues: the LED is blue while Wi-Fi is on, green in USB drive mode, and flashes red every 30 s on
  battery at 10 % or below. With Sound at Alerts or Alerts + Keys, the device beeps twice the first time the battery
  gets low after each start; at Alerts + Keys it also clicks for each key press and tap. Settings → System → LED
  Cues (On by default) and Settings → Controls → Sound (Off, Alerts, Alerts + Keys; Off by default).

### Changed

- Holding both side keys no longer puts the device to sleep. The power button still does.
- The device's network names are CrossMono's: the web interface and Calibre Connect answer at
  `http://crossmono.local/` instead of `crosspoint.local`, the hotspot is `CrossMono-Reader`, and routers list
  `CrossMono-Reader-…` ([#16](https://github.com/nandanito/crossmono/issues/16)). Bookmarks to
  `crosspoint.local` need the new address.

### Fixed

- Updates over Wi-Fi ended with "Update Failed" since GitHub made a header in its download answers longer than the
  FreeInk SDK could read. Font downloads (Settings → Reader → Manage Fonts) use the same kind of GitHub link and get
  the same fix. The fix is in the FreeInk SDK, which is now at `6a208c0`
  (<https://github.com/nandanito/crossmono/blob/main/docs/decisions/0015-sdk-pin-ahead-of-a-release.md>). Devices on
  0.1.0 or 0.2.0-rc.1 cannot get this fix over Wi-Fi: install the new version from the install page
  (<https://crossmono.github.io>) or with esptool.

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `6a208c0`, ahead of the base's `5e94fe7`. It is the commit CrossPoint `develop` pins. For the
  PaperMono it also brings the SDK's touch bring-up fix (CrossMono's own fix for #4 stays until the next sync), a
  Bluetooth connect fix, and no repeated request after connecting.
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>

## [0.2.0-rc.1] - 2026-11-11

The first release candidate for 0.2.0: CrossMono works from the keys and tells you what it is doing. Install it by
hand from the install page's test build or with esptool; updates over Wi-Fi do not offer release candidates. A USB
install erases the Bluetooth pairings and the keys of protected books; books, settings and Wi-Fi networks on the SD
card stay.

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet, because we do not have one. It has
the same keys, LED and buzzer, so the new features should work on it. If you have a Lite, save a backup of the flash
before you install (<https://github.com/nandanito/crossmono/blob/main/docs/install.md#coming-from-m5stacks-firmware>),
and please tell us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- Holding both side keys goes Home from any screen
  ([#5](https://github.com/nandanito/crossmono/issues/5)).
- LED and sound cues: the LED is blue while Wi-Fi is on, green in USB drive mode, and flashes red every 30 s on
  battery at 10 % or below. With Sound at Alerts or Alerts + Keys, the device beeps twice the first time the battery
  gets low after each start; at Alerts + Keys it also clicks for each key press and tap. Settings → System → LED
  Cues (On by default) and Settings → Controls → Sound (Off, Alerts, Alerts + Keys; Off by default).

### Changed

- Holding both side keys no longer puts the device to sleep. The power button still does.
- The device's network names are CrossMono's: the web interface and Calibre Connect answer at
  `http://crossmono.local/` instead of `crosspoint.local`, the hotspot is `CrossMono-Reader`, and routers list
  `CrossMono-Reader-…` ([#16](https://github.com/nandanito/crossmono/issues/16)). Bookmarks to
  `crosspoint.local` need the new address.

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `5e94fe7`
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>

## [0.1.0] - 2026-11-07

The first release. It is 0.1.0-rc.1 plus one fix: the web interface footer (under Fixed).

**Tested on the full PaperMono only.** The PaperMono-Lite has not been tested yet, because we do not have one. If you
have a Lite, save a backup of the flash before you install
(<https://github.com/nandanito/crossmono/blob/main/docs/install.md#coming-from-m5stacks-firmware>), and please tell
us how it went in an issue (<https://github.com/nandanito/crossmono/issues/new/choose>).

### Added

- PaperMono and PaperMono-Lite from one firmware image. The model is detected at boot and shown in About; Settings →
  System → Model overrides it (ADR 0012).
- About also shows the CrossPoint base version and the FreeInk SDK commit.
- Release assets: the OTA image, a full image for offset 0x0, the `.elf`, `SHA256SUMS` and a manifest for the web
  flasher (ADR 0009). Each release also has `crossmono-<version>-LICENSE.txt`, one text file with every licence
  in the firmware image and the exact source commits.
- An install guide (<https://github.com/nandanito/crossmono/blob/main/docs/install.md>) and the install page
  <https://crossmono.github.io>.
- Third-party notices: the licences of everything in the firmware image, and how to get the source of a release
  (<https://github.com/nandanito/crossmono/blob/main/THIRD-PARTY-NOTICES>). The firmware image as a whole is
  distributed under the GNU GPL version 3, because it includes wolfSSL; CrossPoint's and CrossMono's code is MIT.
- A stack-budget check in CI: each measured task's deepest call path against its stack (ADR 0010).

### Changed

- New partition table with two 7.9 MiB app slots and no SPIFFS (ADR 0005). The first install is a full flash; it
  erases the device secret and Bluetooth pairings, but not the SD card.
- CrossMono name and logo on the boot and sleep screens, in About, in the web interface and in the USB device
  names.
- CrossMono's own version numbers, starting at 0.1.0 (ADR 0004). The firmware's HTTP requests send
  `User-Agent: CrossMono-ESP32-<version>`.
- Updates come from CrossMono's GitHub releases. An image larger than the app slot is refused before the slot is
  erased.

### Fixed

- Touch sometimes did not come back after sleep and wake
  ([#4](https://github.com/nandanito/crossmono/issues/4)).
- The web interface footer said "Open source under the MIT license". It now says that the code is MIT-licensed and
  that the firmware image is GPLv3, because it includes wolfSSL.

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `5e94fe7`
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>

## [0.1.0-rc.1] - 2026-11-06

### Added

- PaperMono and PaperMono-Lite from one firmware image. The model is detected at boot and shown in About; Settings →
  System → Model overrides it (ADR 0012).
- About also shows the CrossPoint base version and the FreeInk SDK commit.
- Release assets: the OTA image, a full image for offset 0x0, the `.elf`, `SHA256SUMS` and a manifest for the web
  flasher (ADR 0009). Each release also has `crossmono-<version>-LICENSE.txt`, one text file with every licence
  in the firmware image and the exact source commits.
- An install guide (<https://github.com/nandanito/crossmono/blob/main/docs/install.md>) and the install page
  <https://crossmono.github.io>.
- Third-party notices: the licences of everything in the firmware image, and how to get the source of a release
  (<https://github.com/nandanito/crossmono/blob/main/THIRD-PARTY-NOTICES>). The firmware image as a whole is
  distributed under the GNU GPL version 3, because it includes wolfSSL; CrossPoint's and CrossMono's code is MIT.
- A stack-budget check in CI: each measured task's deepest call path against its stack (ADR 0010).

### Changed

- New partition table with two 7.9 MiB app slots and no SPIFFS (ADR 0005). The first install is a full flash; it
  erases the device secret and Bluetooth pairings, but not the SD card.
- CrossMono name and logo on the boot and sleep screens, in About, in the web interface and in the USB device
  names.
- CrossMono's own version numbers, starting at 0.1.0 (ADR 0004). The firmware's HTTP requests send
  `User-Agent: CrossMono-ESP32-<version>`.
- Updates come from CrossMono's GitHub releases. Without a release the device shows "No update available"; an
  image larger than the app slot is refused before the slot is erased.

### Fixed

- Touch sometimes did not come back after sleep and wake
  ([#4](https://github.com/nandanito/crossmono/issues/4)).

### Upstream

- CrossPoint base: 2.0.0 (`42d58daa`)
- FreeInk SDK: `5e94fe7`
- Changes in CrossPoint 2.0.0: <https://github.com/crosspoint-reader/crosspoint-reader/releases/tag/2.0.0>
