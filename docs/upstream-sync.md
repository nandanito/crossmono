# Syncing with CrossPoint

CrossMono's `main` shares history with CrossPoint's `develop` ([ADR 0001](decisions/0001-repo-and-upstream.md)).
We merge upstream at each CrossPoint release. This file is the procedure, and the list of upstream files we edit
(the seams).

## One-time setup in a new clone

```sh
git remote add upstream https://github.com/crosspoint-reader/crosspoint-reader.git
git remote set-url --push upstream DISABLED        # never push to CrossPoint by accident
git config remote.upstream.tagOpt --no-tags        # keep upstream tags out of our tag namespace...
git config --add remote.upstream.fetch '+refs/tags/*:refs/tags/upstream/*'   # ...and fetch them as upstream/<tag>
git fetch upstream
git submodule update --init
```

Push our own tags one by one (`git push origin 0.1.0`), never with `--tags`.

## When to sync

- At every CrossPoint release (a new tag, final or `rc`). Last sync: `2.1.0` (`67cd59b8`, FreeInk SDK `f588436f`),
  2026-12-16. The SDK pin is CrossPoint's again, so the exception in
  [ADR 0015](decisions/0015-sdk-pin-ahead-of-a-release.md) ended with this sync.
- Between releases only for a fix we need; merge `upstream/develop` at a known commit, the same way.
- Goal for 1.0: never more than one CrossPoint release behind.

Open after the 2.1.0 sync:

- Release licence asset: **the switch to CrossPoint's script is deferred** (2026-12-17). CrossPoint's
  `scripts/build_release_license.py` (crosspoint-reader#4064) arrived with 2.1.0 and is not used;
  `scripts/mono/release_license.py` still writes `crossmono-<version>-LICENSE.txt`. Take the switch up when CrossPoint's
  script meets both conditions:
  1. it lists every library in our `.pio/libdeps/papermono-gh_release` (at 2.1.0 AnimatedGIF is missing);
  2. it stops on a downloaded library that it does not list (at 2.1.0 it only reads the ones in its own list).

  Ours does both, and it also stops when a platform package is not the version we checked. That stop is work at a sync,
  on purpose: it makes us look at what changed in the image. Switching now would mean their script, our notices appended
  to it and a new check, which is more parts than today and checks less. When both conditions are met, in its own PR:
  - In `release.yml`, run CrossPoint's script with `--output "$RUNNER_TEMP/LICENSE.txt"` (our asset name stays), and
    keep a check in `package_release.py` that fits its output. Then delete our script and
    `test/mono/test_release_license.py`.
  - CrossPoint's script collects `LICENSE`, `licenses/`, the downloaded libraries, the platform package versions and
    some source comments. It does not include `THIRD-PARTY-NOTICES` (where section 4 quotes TinyUSB's holders, TLSF,
    fast_float and two wpa_supplicant holders), nor our `PACKAGE_TEXTS` (cJSON, Cadence) and ESP-IDF header
    notices. Keep them in the asset: run CrossPoint's script, then append `THIRD-PARTY-NOTICES` and those
    collections with a small step of ours, or offer them to CrossPoint first.
  - Point `THIRD-PARTY-NOTICES` at CrossPoint's notices and keep only what CrossMono adds
    ([ADR 0011](decisions/0011-community-launch.md), addenda 2026-11-05 and 2026-11-06).

Seen on CrossPoint's `develop` for the next sync (read at `1967e86b`, 2026-12-24; the sync comes right after 0.3.0,
[ADR 0017](decisions/0017-interface.md)):

- A trial merge into 0.2.2 conflicts in three files, all seams: `.github/workflows/ci.yml`, `src/SettingsList.cpp` (the
  settings list becomes a constant table, `48e75bb2`) and `src/network/OtaUpdater.cpp` (`ebccd997`, see its row below).
- `59f98126` removes five fields of `ThemeMetrics`, `9424a2d6` moves the list margins to `UiAppHost`, and `54548008`
  adds `TouchView` to `MappedInputManager` and removes `isReaderActivity()` from the clip selection. Check our theme and
  the navigation bar against them.
- `36156d4a` makes footnotes selectable by touch. Test it with the navigation bar.
- The SDK pin moves to `564922d1`. `updateDigitalTwoButton()` (the two-key Home) is unchanged there.

Checks for every sync:

- Our SDK pin may be ahead of CrossPoint's release ([ADR 0015](decisions/0015-sdk-pin-ahead-of-a-release.md)).
  Before the merge, compare `git ls-tree refs/tags/upstream/<version> freeink-sdk` with `git ls-tree HEAD
  freeink-sdk`, and after `git -C freeink-sdk fetch` check `git -C freeink-sdk merge-base --is-ancestor <ours>
  <theirs>`. Git's merge takes the newer pin when one contains the other and reports a conflict when they differ
  (conflict rules below).
- A new pioarduino platform stops `scripts/mono/release_license.py` until the third-party code in the new image's
  `firmware.map` is checked again: update `PACKAGES`, `PACKAGE_TEXTS` and `THIRD-PARTY-NOTICES` section 4.
- CrossPoint's `scripts/patch_arduino_dns.py` (crosspoint-reader#4562) patches Arduino 3.3.11's `hostByName()` and
  stops the build on another framework version; our environments inherit it through `${base.extra_scripts}`.
- Compare the action versions in our rewritten workflows (`ci.yml`, `release.yml`, `pr-firmware-links.yml`) with
  each action's latest major, and read the release notes before raising one. `astral-sh/setup-uv` publishes no
  major tags since v8, so ours names an exact release (`@v10.4.2`). There is no Dependabot: it would also open PRs
  against CrossPoint's workflow files, which follow upstream at a sync.

## Procedure

```sh
git fetch upstream
git switch main && git pull --ff-only
git switch -c sync/crosspoint-<version>
git merge --no-ff --log refs/tags/upstream/<version>   # or upstream/develop for a between-release sync
git submodule update --init                            # check out the merged SDK pin (ADR 0015)
```

Then:

1. Resolve conflicts with the rules below.
2. Check every seam in the table (`grep` for the CrossMono change in each file; it must still be there and still
   make sense).
3. Read the upstream changes to `.github/workflows/*`, `partitions.csv` and `platformio.ini` even if they merged
   cleanly; copy useful CI changes into our workflows by hand. Git can also merge an upstream hunk into our
   rewritten `ci.yml` without a conflict (the 2.0.0 sync did); check that result too. A change to `partitions.csv`
   does not change the PaperMono builds, but compare it with `partitions_papermono.csv`.
4. Read the SDK changes since the old pin (`git -C freeink-sdk log --oneline <old>..<new>`), especially anything
   for the PaperMono.
5. Build the development and release environments, run the host tests (`pio run -t unit-tests`), and run the size
   gate (`python3 scripts/mono/size_gate.py --env papermono-gh_release`) and the stack budget
   (`scripts/mono/stack-budget.sh`). The host tests check that each task in `scripts/mono/stack_budget.py` still
   finds its stack size; if CrossPoint or the SDK added a task, add it to that table.
6. Commit the merge, push the branch, open a PR titled `chore: sync CrossPoint <version>`. Note in the PR the new
   base commit, the new SDK pin and any seam that needed rework.
7. Merge with a **merge commit**. Never squash or rebase a sync.
8. In the sync PR, update the **Upstream** block of `[Unreleased]` in `CHANGELOG.md`: the new CrossPoint base
   (version and commit), the SDK pin, and a link to CrossPoint's release notes.

### Conflict rules

- **Upstream wins in files it owns.** Outside the seams table we take upstream's version as is.
- **In a seam, take upstream's version first, then re-apply our change on top.** Keep our change as small as
  before; if upstream now offers a hook or a flag that makes our change unnecessary, drop ours and use theirs.
- **Never resolve a conflict by deleting an upstream file** ([ADR 0006](decisions/0006-stripping.md)).
- Files we own outright (below) do not conflict; if upstream adds a file with the same path, rename ours.
- **SDK pin conflict:** take CrossPoint's pin if it contains ours; otherwise keep ours and say so in the PR
  ([ADR 0015](decisions/0015-sdk-pin-ahead-of-a-release.md)).

## Seams: upstream files we edit

Line numbers are at the bootstrap base `60d3c8bb`. Update this table in the same PR that adds, moves or removes a
seam.

| File | What we change | Status |
|---|---|---|
| `CLAUDE.md` | Was a symlink to `AGENTS.md`; now a real file that imports `@AGENTS.md` and adds CrossMono rules | edited |
| `platformio.ini` | PaperMono environments (`571-623`): `board_build.partitions = partitions_papermono.csv` in each ([ADR 0005](decisions/0005-partitions.md)) | edited |
| `platformio.ini` | A `[crossmono]` version section inserted below `[crosspoint]` (`6-7`); PaperMono environments (`571-623`): `extra_scripts` adds `pre:scripts/mono/version_flags.py`, the `-DCROSSPOINT_VERSION` lines are removed (`584,603,620`), USB strings are CrossMono's (`582-583,601-602,618-619`) ([VERSIONING.md](../VERSIONING.md)) | edited |
| `platformio.ini` | A `[crossmono_cues]` section below `[crossmono]` with the SDK's `LedManager` and `Buzzer`; each PaperMono environment (`575`, `599`, `619` at the 2.0.0 base) gets `lib_deps = ${base.lib_deps} ${crossmono_cues.lib_deps}` ([ADR 0014](decisions/0014-cues-and-keys.md)). If upstream changes `[base] lib_deps`, ours follow through `${base.lib_deps}` | edited |
| `src/network/OtaUpdater.cpp` | Release URL: `checkForUpdate()` reads `mono::otaReleaseUrl()` from `src/mono/OtaRelease.h` and logs it (`24-26`; lines in this file as of 0.2.2). That is our `releases/latest` (`CROSSMONO_OTA_RELEASE_URL`), so a `0.y.z` build is never offered a CrossPoint release, or with Release Candidates on the site's channel file (`CROSSMONO_OTA_CANDIDATE_URL`, [ADR 0016](decisions/0016-patch-releases-and-candidate-channel.md)); build flags can point a test build elsewhere. In `checkForUpdate()` the asset name is `crossmono-<tag>-<board>.bin` from `mono::formatAssetName` (`49`, `57`), which refuses a name longer than the 48-byte buffer | edited |
| `src/network/OtaUpdater.cpp` | In `checkForUpdate()`, a 404 from the release URL returns `NO_UPDATE` (`67-71`): with no release yet, or no channel file, the screen says "No update available", not "Update failed" | edited |
| `src/network/OtaUpdater.cpp` | The body of `isUpdateNewer()` is one call to `mono::isNewerVersion` (`101-104`): `X.Y.Z-dev+<sha>` < `X.Y.Z-rc.N` < `X.Y.Z`, candidates by number, and a version it cannot read is never newer ([ADR 0016](decisions/0016-patch-releases-and-candidate-channel.md), [VERSIONING.md](../VERSIONING.md#version-order)). CrossPoint's `develop` replaced the same body with `ota_version::isNewerThan` (`ebccd997`, `src/network/OtaVersion.h`), which does not order two candidates: at the next sync keep ours and leave `OtaVersion.h` unused. Its host test `test/ota_version` arrives with it and runs on its own; ours is the `MonoOtaVersion` suite | edited |
| `src/network/OtaUpdater.cpp` | In `installUpdate()`, before `esp_ota_begin` (`156`): `otaSize` from the release JSON against the slot size, `TOO_LARGE_ERROR`. We carry it; it is not offered to CrossPoint yet (on hold: offer it when CrossPoint nears its slot or this seam conflicts at a sync). Drop ours if theirs lands | edited |
| `src/network/OtaUpdater.h` | `TOO_LARGE_ERROR` added as the last error value, after `WRONG_DEVICE_ERROR` (`24`) | edited |
| `src/activities/settings/OtaUpdateActivity.cpp` | `TOO_LARGE_ERROR` shows the existing `STR_FIRMWARE_TOO_LARGE` under "Update failed" (`195`); the `NO_UPDATE` comment (`30-31`) also names the no-release case | edited |
| `src/network/HttpDownloader.cpp` | User-Agent (`33`): `CrossMono-ESP32-<version>` instead of `CrossPoint-ESP32-<version>` | edited |
| `src/activities/boot_sleep/BootActivity.cpp` | Our logo and name: the include (`7`) and the two draw lines (`16-17`) use `MonoLogo120` (`src/mono/images/`) and `mono::NAME` (`src/mono/Brand.h`) instead of `Logo120` and `tr(STR_CROSSPOINT)` | edited |
| `src/activities/boot_sleep/SleepActivity.cpp` | The same on the default sleep screen: the include (`31`) and the two draw lines (`827-828` at the 2.0.0 base) | edited |
| `src/activities/boot_sleep/SleepActivity.cpp` | One include (`34`) and `mono::cleanForSleep()` in `renderBlankSleepScreen()` (`1201`): four clean refreshes before sleep ([ADR 0017](decisions/0017-interface.md), addendum 2026-12-27). It works because each sleep screen that replaces the whole picture draws the blank frame first, and the others (Quick Resume, transparent) do not. At a sync, check that this is still so | edited |
| `src/activities/settings/AboutActivity.cpp`, `.h` | On PaperMono builds: a "Model" row after "Device" ([ADR 0012](decisions/0012-boot-model-probe.md)), and "CrossPoint base" and "FreeInk SDK" rows after "Firmware" (`CROSSMONO_UPSTREAM_VERSION`, `CROSSMONO_SDK_COMMIT`; `version_flags.py` defines them only in files that name them). Enum entries (`26`), names (`61`), values (`168`), and `+ 3 * FREEINK_DEVICE_PAPERMONO` in `ITEM_COUNT` (header `17`; lines at the 2.1.0 sync). CrossPoint's own `static_assert(ITEM_ENUM_COUNT == ITEM_COUNT)` checks the count. The "Firmware" row already shows the CrossMono version | edited |
| `src/network/html/shared/Header.html.inc`, `Footer.html.inc` | The name "CrossMono" (header `11`, footer `4`); in the footer also the tagline, the links (our site, our repository, CrossPoint) and the bottom line with [ADR 0002](decisions/0002-identity-and-scope.md)'s wording and the licence (MIT code, GPLv3 image) (`4-7`) | edited |
| `src/network/html/*.html` | `<title>` of the six pages (`6`); in `FilesPage.html` also the folder title (`1220`) and the conversion log header (`3179`). Lines at the 2.0.0 base | edited |
| `src/network/html/assets/crosspoint-icon.svg` | Content replaced by our logo, a copy of `src/mono/images/logo.svg` written by `scripts/mono/make_logo.py`; the path and its route stay | edited |
| `src/main.cpp` | One include, and `mono::probeAtBoot()` right after `halTiltSensor.begin()` (`766` at the 2.1.0 sync): detects the model and holds the radio pins low ([ADR 0012](decisions/0012-boot-model-probe.md)) | edited |
| `src/main.cpp` | One include, and `!mono::homeChord().isActive()` in the held-power sleep condition, after `mappedInputManager.powerSleepRequested()` (`1286` at the 2.1.0 sync): holding both side keys goes Home instead of sleeping ([ADR 0014](decisions/0014-cues-and-keys.md), GitHub #5). CrossPoint's `PowerButtonInput` sees the chord as a long power hold, so this guard is what keeps it from sleeping; its consumed-release path returns right after. The PaperMono click block below is unchanged; the chord stays out of it because `MappedInputManager::mapButton()` reports no button while the chord holds the keys | edited |
| `src/main.cpp` | One include and three calls to `src/mono/Cues.cpp` ([ADR 0014](decisions/0014-cues-and-keys.md); lines at the 2.1.0 sync): `mono::beginCues()` after `SETTINGS.loadFromFile()` (`803`); `mono::updateCues()` after `bleturner::tick()` (`1034`), before the USB drive return, so its green LED shows; `mono::stopCues()` in `enterDeepSleep()` before `halTiltSensor.deepSleep()` (`649`), because the IO expander stays powered in sleep. `src/mono/Cues.cpp` does all its I2C (LED writes with read-back, battery and USB polls) under `RenderLock` (`src/activities/RenderLock.h`), because the SDK's IO expander and PM1 writes are unlocked read-modify-writes and the render task uses the same bus; drop the lock when the SDK serializes them | edited |
| `src/MappedInputManager.cpp` | One include and three one-line hooks to `src/mono/KeyChord.h` ([ADR 0014](decisions/0014-cues-and-keys.md), GitHub #5; lines at the 2.1.0 sync): `mono::updateHomeChord(gpio, deferHomeButtonAction)` after `gpio.update()` in `update()` (`21`), before `powerButtonInput.update()`; the second argument keeps a chord that starts in a blocking loop's `update(true)` until the main loop's next update, because an HTTP upload updates twice before it looks for Home; `mapButton()` (`190`) returns false while the chord holds the keys, so no Power binding fires from it and the stray Up/Down or Back/Confirm that the SDK reports when the keys are let go one after the other is dropped; `wasHomeGesture()` (`443-444`) is also true when the chord starts. `KeyChord` depends on the SDK's `updateDigitalTwoButton()` and the private `TWO_BUTTON_HOLD_MS` (650): re-check both whenever the SDK pin moves (at `f588436f` a PMIC click reports held time 0, SDK #211). Re-check `BoardConfig::ACTIVE.input.up/down` too (`KeyChord.cpp` reads them like the SDK). Offer upstream after the device test | edited |
| `src/MappedInputManager.cpp`, `.h` | Hooks to `src/mono/PowerRelease.h` (GitHub #25; lines at the 2.1.0 sync). A power click is a one-tick pulse on the PaperMono, and screens that block in a transfer read input with `update(true)`, which loses its release. `update()` (`32`, after `powerButtonInput.update()`) keeps a short power release (`powerButtonInput.wasShortReleased()`) seen by `update(true)`; it is reported once, in the next main-loop update, by `wasReleased(Button::Power)` (`488`, after CrossPoint's early return for classified double-click boards, which defer their clicks themselves) and, in the header, by `wasPowerSingleClick()` (`55`), for sleep and Refresh Screen; never while the chord holds the keys, and never inside `update()`, so CrossPoint's click classifier and Bookmark mapping do not see it twice. `wasPowerConfirmClick()` (`458`) leaves out a click whose press or release an `update(true)` read, because Confirm would act on the screen with the transfer's result; a click that no `update(true)` reads, for example while a finished file is checked, is a normal click and still Confirm, as in CrossPoint. In the header, one include (`7`), and `resetHomeButtonInput()` (`138`) drops a kept release when the screen changes. Only the PaperMono default (double click Ignore) uses it. Offer upstream after the device test, as members like `deferredPowerSleepFrame` | edited |
| `src/activities/network/CrossPointWebServerActivity.cpp` | One include; `AP_SSID` and `AP_HOSTNAME` (`26`, `28` at the 2.0.0 base) come from `src/mono/Brand.h`: hotspot `CrossMono-Reader`, mDNS `crossmono` in both Wi-Fi modes and in the URL and QR code on screen (GitHub #16) | edited |
| `src/activities/network/CalibreConnectActivity.cpp` | One include; `HOSTNAME` (`17` at the 2.0.0 base) is `mono::HOSTNAME`, so Calibre Connect also answers at `crossmono.local` (GitHub #16) | edited |
| `src/activities/network/WifiSelectionActivity.cpp` | One include; the DHCP hostname (`478-485` at the 2.0.0 base) is `mono::DHCP_HOSTNAME_PREFIX` plus the MAC, so routers list `CrossMono-Reader-…` (GitHub #16) | edited |
| `.github/workflows/ci.yml` | Rewritten ([ADR 0010](decisions/0010-quality-and-ci.md)): runs on `main` and pull requests; cppcheck on `papermono`; builds `papermono` and `papermono-gh_release` only; checks the full image and uploads it with the app image; runs the flash-size gate. A `stack-budget` job builds `papermono-gh_release` with `-fstack-usage -fcallgraph-info=su` and runs `scripts/mono/stack-budget.sh`; `Test Status` needs it | edited |
| `test/test_remote_button_input.py` | Two lines in the C++ harness, after `#include "MappedInputManager.h"` (`40`): include `mono/KeyChord.h` and an empty `mono::updateHomeChord()` with the same two parameters, because the test compiles the text of `MappedInputManager::update()`, which calls it; and two more with `mono/NavBar.h` and an empty `mono::navBarTapped()`, for `wasHomeGesture()`, `wasPressed()` and `wasReleased()`; and an empty `rememberTouchHeldTime()`, which the last two call. Also `checkTransferPowerClick()` before `main()` and its call: a power click during a transfer is kept for the main loop, but not as Confirm (`src/mono/PowerRelease.h`) | edited |
| `test/test_side_button_orientation.py` | One line after `#undef private` (`50` at the 2.1.0 sync): a stub `mono::homeChord()`, because the test compiles the text of `MappedInputManager::mapButton()`, which checks the chord. Our `KeyChord.h` cannot be included there: the test's `struct HalGPIO` stub clashes with its `class HalGPIO` declaration under `-Werror` | edited |
| `test/test_dictionary_side_button_navigation.py` | One line after `#include "MappedInputManager.h"` (`51` at the 2.1.0 sync): the same stub `mono::homeChord()`, for the same reason. Neither CMake nor our CI runs this script; run it by hand at a sync (`python3 test/test_dictionary_side_button_navigation.py`) | edited |
| `scripts/git_branch.py` | `'papermono'` left out of the development-environment list, with a comment (`82-86` at the 2.1.0 sync): `scripts/mono/version_flags.py` sets `CROSSPOINT_VERSION` for the PaperMono environments ([VERSIONING.md](../VERSIONING.md)), and both middlewares on one file break the build. CrossPoint added the PaperMono in crosspoint-reader#4508; if it adds boards to the list, keep ours out | edited |
| `test/CMakeLists.txt` | One line after `include(GoogleTest)` (`39`), `add_subdirectory(mono)`, adds our host tests in `test/mono/` | edited |
| `.github/workflows/pr-firmware-links.yml` | Follows the `CI` workflow; links only the PaperMono development build, with an esptool command instead of CrossPoint's flasher | edited |
| `.github/workflows/release.yml` | Rewritten ([ADR 0009](decisions/0009-install.md), [RELEASING.md](../RELEASING.md#the-release-workflow)): runs on a pushed `N.N.N` or `N.N.N-rc.N` tag, or by hand with `tag` and `dry_run`; builds `papermono-gh_release` or `papermono-gh_release_rc`, packages and checks the assets with `scripts/mono/package_release.py`, takes the notes from `CHANGELOG.md` and creates the GitHub release. After the build, `scripts/mono/release_license.py` writes the licence asset `crossmono-<version>-LICENSE.txt`, which `package_release.py` checks and lists in `SHA256SUMS` ([ADR 0009](decisions/0009-install.md), addendum 2026-11-06). Upstream's attached assets to a release published by hand, for eight boards, and passes an LCP release key secret that we do not have. Since 2.1.0, upstream's also attaches a `LICENSE` asset from `scripts/build_release_license.py`; we keep our own for now ("Open after the 2.1.0 sync" above) | edited |
| `README.md` | A four-line note at the top (`1-4`) says the repository is CrossMono and points at `.github/README.md`, our README, which GitHub shows first. The rest stays CrossPoint's, so its changes merge cleanly ([ADR 0011](decisions/0011-community-launch.md), addendum 2026-11-05) | edited |
| `LICENSE` | Our copyright line below upstream's (`4`); upstream's text unchanged, including its paragraph on the GPLv3 image (crosspoint-reader#4064, merged at the 2.1.0 sync) | edited |
| `.github/ISSUE_TEMPLATE/*`, `.github/PULL_REQUEST_TEMPLATE.md` | Rewritten as CrossMono templates: our links, our labels (`bug`, `enhancement`), the model instead of CrossPoint's device list. At a sync keep ours and read upstream's diff for anything worth copying | edited |
| `.github/FUNDING.yml` | Emptied (a comment only), so GitHub no longer shows CrossPoint's sponsor link on our repository | edited |
| `src/activities/home/HomeActivity.cpp` | Book progress on the cover tile also with our theme, where the code asks for Lyra or Cover Grid (`294-295`; in the rows for the 0.3.0 interface, an edited row gives the lines after our edit, a planned row the lines at the 2.1.0 base) ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/SettingsList.cpp` | PaperMono builds only, at the 2.0.0 base: the "Model" setting at the end of System (`212-217`), "LED Cues" after it, then "Release Candidates" ([ADR 0016](decisions/0016-patch-releases-and-candidate-channel.md)), and "Sound" in Controls after the haptics block (`137`) ([ADR 0014](decisions/0014-cues-and-keys.md)) | edited |
| `src/CrossPointSettings.h` | Fields `modelOverride`, then `ledCues` and `sound` (the cues, [ADR 0014](decisions/0014-cues-and-keys.md)), then `releaseCandidates` ([ADR 0016](decisions/0016-patch-releases-and-candidate-channel.md)), after `slideSwitchAction` (`415-416` at the 2.0.0 base) | edited |
| `lib/I18n/translations/english.yaml` | New keys only, after `STR_MOVE_FINISHED_TO_READ` (`178-181` at the 2.0.0 base): `STR_MODEL`, `STR_MODEL_AUTO`, `STR_MODEL_PAPERMONO`, `STR_MODEL_PAPERMONO_LITE`, then `STR_LED_CUES`, `STR_SOUND`, `STR_SOUND_ALERTS`, `STR_SOUND_ALERTS_AND_KEYS`, `STR_RELEASE_CANDIDATES`, `STR_THEME_CROSSMONO`. Other languages fall back to English | edited |
| `src/components/UITheme.cpp` | One include (`21`) and, on PaperMono builds, one `case` in `setTheme()` (`73-85`) for the CrossMono theme, `src/mono/theme/MonoTheme.h` ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/components/UITheme.cpp` | On PaperMono builds, `getMetrics()` keeps the strip height while our theme is active (`94-98`), so every screen leaves room for the navigation bar; only where there can be one (`mono::navBarHasStrip()`): in Portrait, and over a book's page only if the page has a bar ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/CrossPointSettings.h` | `CROSSMONO = 5`, last in `UI_THEME` (`210-211`) ([ADR 0017](decisions/0017-interface.md)). The number is saved in `settings.json`: if CrossPoint adds a theme with the same number, ours keeps 5 or the devices need a migration | edited |
| `src/CrossPointSettings.h` | The field `readerNavBar` after `releaseCandidates` (`447-449`), on by default ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/SettingsList.h` | On PaperMono builds, our theme's name last in `homeThemeValues()` (`282-299`) ([ADR 0017](decisions/0017-interface.md)). The setting saves the position in this list. CrossPoint leaves out the last name, Cover Grid, on a board without PSRAM; ours never leaves one out, so that no name can move to another theme's number. CrossPoint's `develop` replaces the function by a table in `SettingsList.cpp` (`48e75bb2`), and its `expand()` drops the last name without PSRAM: move both rules there | edited |
| `src/SettingsList.cpp`, `lib/I18n/translations/english.yaml` | On PaperMono builds, the setting Navigation Bar in Reader, last in the Reader group (`141-145`), so that it stands above Customise Status Bar; `STR_READER_NAV_BAR` and `STR_NAV_BAR_MENU` after `STR_RELEASE_CANDIDATES` ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/MappedInputManager.cpp` | One include (`15`) and six hooks to `src/mono/NavBar.h` ([ADR 0017](decisions/0017-interface.md)). `wasScreenTapped()` (`277`) and `wasScreenLongPress()` (`313`) leave the bar out; without the second, a slow tap on the bar would count as a long press in the image viewer. `wasPressed()` and `wasReleased()` report a tap on the Back slot as the Back button (`486-489`, `510-513`), not as `wasBackGesture()`, because a book ignores that swipe. `wasHomeGesture()` (`451`) and `wasLightPanelGesture()` (`459-460`) are also true for a tap on their slot. `wasScreenTouchDown()` and `wasScreenTouchPressed()` have no hook on purpose: they highlight a row or start a text selection, and nothing lies under the bar there. Check that again when a sync adds a way to read touches | edited |
| `src/MappedInputManager.cpp` | `wasMenuGesture()` (`442-445`) is also true for a tap on Menu in the bar on the page of a book ([ADR 0017](decisions/0017-interface.md)). The readers ask it through `ReaderUtils::isTouchMenuGesture()`, before that looks at the setting Touch controls while reading (`touchReaderControls`) | edited |
| `src/activities/util/KeyboardEntryActivity.cpp` | The keyboard ends above the strip on touch boards too, where CrossPoint assumes there is none: the height in `keyboardRect()` (`576-578`) and the lower edge of the last row's touch area (`1047`) ([ADR 0017](decisions/0017-interface.md)). Without a strip both give CrossPoint's values | edited |
| `src/activities/util/KeyboardEntryActivity.cpp`, `.h` | On a touch board in landscape the letter keyboard covered the text field (y = 145 against 167 on a 480 px high screen). `inputTop()` (`547-553`) leaves out the wide gap above the text there, and `keysHeight()` (`555-567`) lets the keys shrink, down to 42 px, so that two lines of text stay free; all layers get the same key height, so the lowest row does not move. Each replaces a sum that CrossPoint uses in two places. In Portrait on 480 x 800 the values are CrossPoint's. In `cursorPositionFromPoint()` (`501-503`) the first line of a longer text no longer takes the taps on the upper part of the second. Offer upstream; drop ours when it lands | edited |
| `src/activities/reader/ReaderActivity.cpp` | One include, and `mono::beginNavBarFrame()` first in `render()` (`265-266`) ([ADR 0017](decisions/0017-interface.md)): the end-of-book menu and the error screens draw a bar, and the page that follows them is the same activity without a header, so nothing else would end the old bar. No test finds this case: at a sync, look for a screen that shows a state with hints and then, without `GUI.drawHeader()`, one without them | edited |
| `src/activities/reader/ClipSelectionActivity.h`, `EpubReaderFootnoteSelectActivity.h` | One include (`16`, `11`) and one member, `mono::OverBookPage`, last in the class (`135`, `58`) ([ADR 0017](decisions/0017-interface.md)): text selection and the footnote picker draw over the book's page, so they have a bar and a strip only if the page is laid out with room for one | edited |
| `src/activities/util/BmpViewerActivity.cpp`, `.h` | The image is drawn again after the control center closes: `drawnVisit` (header `27`, set in `onEnter()`, `171`) is compared in `loop()` (`456-460`) ([ADR 0017](decisions/0017-interface.md)). CrossPoint's viewer draws only in `onEnter()`, so the control center's panel stayed on the screen; the bar makes that easy to reach. Offer upstream; drop ours when CrossPoint's viewer draws in `render()` | edited |
| `src/activities/util/BmpViewerActivity.cpp` | One include (`20`). JPEG and PNG pictures end above the bar: `fitImage()` takes the height of the strip (`32-40`), which `renderImage()` passes (`121-124`); the sleep cover keeps the full screen. `onEnter()` clears the old bar (`172`), because the next picture is the same visit ([ADR 0017](decisions/0017-interface.md)) | edited |
| `src/activities/ActivityManager.cpp` | One include (`29`) and two hooks ([ADR 0017](decisions/0017-interface.md)). `renderTaskLoop()` calls `mono::finishNavBarFrame()` after each render (`97`): while a screen is drawn again, the bar on the panel keeps its taps, and a frame that ends without a bar ends the old one. A tap on the bar's Home skips `handleHomeGesture()` (`139-140`): the reader menu uses it to close itself on the Home swipe, but a button that says Home has to go Home | edited |
| `lib/hal/HalDisplay.cpp`, `.h` | On PaperMono builds, a full refresh is a clean one with the driver's balanced grey waveform ([ADR 0017](decisions/0017-interface.md), addendum 2026-12-25): `startRefresh()` (`59-73`), used in `displayBuffer()` (`76-89`) and `displayGrayscaleBase()` (`160-163`); `displayBufferAsync()` (`110-113`) goes through `displayBuffer()`. `refreshesSinceClean()` counts the fast ones (header `64-68`, `143-146`). Do not send the driver's own full refresh: it turns the panel grey. Offer to the FreeInk SDK; drop ours when its driver does the same | edited |
| `src/activities/ActivityManager.cpp`, `src/activities/reader/EpubReaderActivity.cpp`, `src/activities/reader/XtcReaderActivity.cpp`, `src/activities/util/KeyboardEntryActivity.cpp`, `src/main.cpp` | One include and one call each to `src/mono/CleanRefresh.h`, which decides when a clean refresh comes ([ADR 0017](decisions/0017-interface.md), addendum 2026-12-25): before a screen is drawn (`95`), right before a page of a book is drawn (EPUB `2301`, not under an open toolbar; XTC `70`), in the keyboard's `onExit()` (`173`), and on Refresh Screen (`1323`). CrossPoint's own requests for a half refresh stay fast ones | edited |
| `src/activities/reader/EpubReaderActivity.cpp` | One include (`65`) and five calls to `src/mono/NavBar.h` for drawing the bar on the page ([ADR 0017](decisions/0017-interface.md)). `renderBook()` adds its height to the bottom margin (`1822`), which is part of the chapter cache key. `renderStatusBar()`, which every page goes through, lifts the status bar by it and draws the bar (`2703-2706`). `renderOverlay()` ends the bar's taps (`2944`), because the toolbar menu covers it, and `closeOverlayToPage()` brings them back (`2936`), because it restores a stored page without drawing it. At a sync, look for a new way to paint or to close the toolbar | edited |
| `src/activities/reader/EpubReaderActivity.cpp`, `.h` | Back in the bar on the page that a link opened ([ADR 0017](decisions/0017-interface.md), addendum 2026-12-26): one include and the member `linkPage` (`src/mono/LinkPage.h`; header `23`, `138`). `navigateToHref()` opens it (`3492`) and `restoreSavedPosition()` closes it (`3557`), both under the lock that guards the jump; `renderStatusBar()` tells it which page is drawn (`2706`); `loop()` takes the tap (`901-909`), before automatic page turning, which drops touches while a page is drawn. CrossPoint's open crosspoint-reader#4239 rewrites the list of return positions and can empty it when a link leads back to where the reader came from. When it lands, call `linkPage.closed()` where the depth drops to 0 (`applyLinkLanding()`, `clearLinkStack()`), and after a landing also `requestUpdate()`, because the page is already drawn with Back by then; otherwise the bar shows a Back that does nothing | edited |
| `src/main.cpp` | One include (`64`) and two calls to `src/mono/theme/ThemeSwitch.h` ([ADR 0017](decisions/0017-interface.md), addendum 2026-12-29): `mono::presetTheme()` before the settings are loaded (`804`) makes the CrossMono theme the default, and `mono::switchThemeOnce()` around `SETTINGS.loadFromFile()` (`805`) switches a device that updates to it once. It depends on `CrossPointSettings::fromJson()` keeping the value in memory for a toggle that is missing in the file or not 0 or 1; check that at a sync. Nothing may draw with the theme before `UITheme::getInstance().reload()` further down | edited |
| `lib/Serialization/PersistableStore.cpp` | `readDocFromFile()` treats a file as missing only if there is no `.bak` beside it either (`hasBackup()`, `11-16`, `36`), so settings survive a power cut between the two renames of a save. A fix for every board, reported as crosspoint-reader#5006: when CrossPoint fixes it, take theirs. `test/mono/StoreBackupTest.cpp` runs it on the SDK's card code | edited |
| `src/activities/reader/EpubReaderActivity.cpp` | `onReturnFromEndOfBook()` sets the jump to the last page only when no chapter is loaded (`1746-1756`); otherwise the next chapter took it. A fix for every board, reported as crosspoint-reader#5008: when CrossPoint fixes it, take theirs | edited |

Not seams:

- `partitions.csv` stays upstream's. The PaperMono environments use our own `partitions_papermono.csv`
  ([ADR 0005](decisions/0005-partitions.md)).
- `src/images/Logo120.h` and `STR_CROSSPOINT` stay upstream's. Our screens draw `src/mono/images/MonoLogo120.h` and
  `mono::NAME`; `STR_CROSSPOINT` also labels CrossPoint's KOReader sync server.
- `src/util/FirmwareIdentity.h` keeps the plugin family `"crosspoint"` (0.1.0 plan): the catalog filters plugins by
  it (`src/activities/plugins/PluginCatalogActivity.cpp:135`), so another family would hide CrossPoint's plugins.
- `USER_GUIDE.md` stays CrossPoint's, although it says "CrossPoint logo" where CrossMono shows its own; our README
  lists what differs on CrossMono ([ADR 0011](decisions/0011-community-launch.md), addendum 2026-11-05).
- Storage and plugin names stay CrossPoint's: `window.CrossPoint` for plugins, the `/.crosspoint/` folder on the SD
  card, and the `crosspoint` token at the start of the UDP discovery reply (`src/network/CrossPointWebServer.cpp`),
  which the Calibre plugin checks (`crosspoint-reader/calibre-plugins`, `crosspoint_reader/ws_client.py`). The
  network names are ours since 0.2.0 (seams table).

Upstream workflows we keep unchanged: `pr-formatting-check.yml` checks semantic PR titles and is used as is.
`release_candidate.yml` and `release-fonts.yml` run only by hand and need CrossPoint's secrets, so they never run
here. Step 3 of the procedure still applies to all three.

Since 2.1.0, CrossPoint's `ci.yml` and `pr-firmware-links.yml` post a firmware size comparison from
`.github/scripts/` (`firmware-stats.py`, `firmware-size-comparison.js`, `pr-firmware-comment.js`). Our rewritten
workflows do not call them; the size gate covers our image. The files stay, unused.

## Carried ahead of a sync

Upstream files that we copied unchanged from CrossPoint's `develop` before the release that brings them. Because
they are byte for byte the same, the sync merges them without a conflict. Do not edit them; if the sync shows a
conflict, CrossPoint changed the file, so take CrossPoint's version. Before the merge,
`git diff main refs/tags/upstream/<version> -- licenses/` shows what CrossPoint changed in them (only
`licenses/README.md` should appear as new).

None after the 2.1.0 sync. Add a row here when a file is copied ahead of a sync again:

| Files | From | Why |
|---|---|---|

## Files we own outright

These are new files; upstream never touches them.

- `src/mono/`, `lib/mono-*`, `scripts/mono/`, `test/mono/`
- `partitions_papermono.csv`
- `.github/README.md` (upstream has no file there; if it adds one, the merge conflicts on it and the sync decides)
- `docs/decisions/`, `docs/roadmap.md`, `docs/upstream-sync.md`, `docs/hardware-test-checklist.md`,
  `docs/install.md`
- `VERSIONING.md`, `RELEASING.md`, `CHANGELOG.md`, `CONTRIBUTING.md`, `SECURITY.md`, `THIRD-PARTY-NOTICES`
