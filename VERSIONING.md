# Versioning

How CrossMono numbers its releases, and how the firmware's update check uses those numbers. The decision behind
this is [ADR 0004](docs/decisions/0004-versioning.md), amended by
[ADR 0016](docs/decisions/0016-patch-releases-and-candidate-channel.md).

Status: decided and built into the PaperMono environments (`scripts/mono/version_flags.py`).

## Scheme

- [SemVer](https://semver.org) `MAJOR.MINOR.PATCH`, starting at `0.1.0`.
- Before 1.0, a minor release (`0.3.0`) is a roadmap milestone. A patch release (`0.2.2`) is everything between two
  milestones: fixes, a CrossPoint sync, and small items that should not wait. Its CHANGELOG section says which.
- Release candidates: `0.2.0-rc.1`, `0.2.0-rc.2`, …

## Tags

- Tags have **no `v` prefix**: `0.1.0`, `0.1.0-rc.1`. The updater reads only `X.Y.Z` and `X.Y.Z-rc.N`, with up to
  nine digits per number (`mono::isNewerVersion` in `src/mono/OtaRelease.h`), and never offers another tag.
  `scripts/mono/package_release.py` refuses to package one.
- A release candidate is published on GitHub with the **pre-release** flag; a final release without it.
- Upstream tags are fetched as `upstream/<tag>` and never pushed ([docs/upstream-sync.md](docs/upstream-sync.md)).

## Version string per environment

The firmware reads its version from the `CROSSPOINT_VERSION` define everywhere (boot screen, About, OTA,
User-Agent). We keep that define name, so upstream code works unchanged, and fill it from our own version.

| Environment | `CROSSPOINT_VERSION` | Example |
|---|---|---|
| `papermono` (development) | `<version>-dev+<short sha>` | `0.1.0-dev+3f2a1c9` |
| `papermono-gh_release_rc` | `<version>-rc.<n>` | `0.1.0-rc.1` |
| `papermono-gh_release` | `<version>` | `0.1.0` |

How the build sets it:

- `[crossmono] version = 0.1.0` in `platformio.ini` is the one place the version is bumped. The three PaperMono
  environments no longer set `-DCROSSPOINT_VERSION` themselves.
- `scripts/mono/version_flags.py` runs before each PaperMono build (listed in the `extra_scripts` of the three
  environments) and defines three macros: `CROSSPOINT_VERSION` as in the table, `CROSSMONO_UPSTREAM_VERSION` from
  `[crosspoint] version` (the CrossPoint base; upstream maintains that line, so it follows each sync with no work
  from us) and `CROSSMONO_SDK_COMMIT` from the checked-out `freeink-sdk` submodule (at least 7 characters; `unknown` in
  a build without git).
- The macros are added only to the translation units that mention one of them, as upstream's
  `scripts/git_branch.py` does for its `default` and `sticky` environments, so a new commit rebuilds a few files,
  not the tree. Use the macros in `.cpp` files; a header that uses one is not seen by the script.
- The release candidate number comes from the environment variable `CROSSMONO_RC` (`CROSSMONO_RC=1` gives
  `0.1.0-rc.1`); the release workflow sets it from the tag ([RELEASING.md](RELEASING.md#the-release-workflow)).
  Without it the rc build stops with an error.
- `python3 scripts/mono/version_flags.py --env papermono-gh_release` prints the three values without building.
- The firmware's own HTTP requests send `User-Agent: CrossMono-ESP32-<version>`
  (`src/network/HttpDownloader.cpp:33`); the release packager (`scripts/mono/package_release.py`) looks for that
  string, up to its terminating NUL, to check that the built version is exactly the tag. OPDS implicit-auth
  requests are made by the SDK and still say `CrossPoint-ESP32-<version>`.

About shows all three on PaperMono builds: "Firmware" (the CrossMono version), "CrossPoint base" and "FreeInk SDK".

## How the updater decides

The updater reads one release, the newest of its channel, and compares that release's tag with `CROSSPOINT_VERSION`
(`OtaUpdater::isUpdateNewer()`, which calls `mono::isNewerVersion` in `src/mono/OtaRelease.h`). It offers the release
only when it is newer.

### Channels

From 0.2.2 ([ADR 0016](docs/decisions/0016-patch-releases-and-candidate-channel.md)); what 0.2.1 and older do is
[at the end](#021-and-older). Both addresses are in `src/mono/OtaRelease.h` (`CROSSMONO_OTA_RELEASE_URL`,
`CROSSMONO_OTA_CANDIDATE_URL`), and a build flag can point a test build at another one
([RELEASING.md](RELEASING.md#testing-ota-with-a-candidate)).

| Release Candidates (Settings → System) | The updater reads | It names |
|---|---|---|
| Off (default) | `releases/latest` of our repository on GitHub | the latest final release, never a candidate |
| On | `https://crossmono.github.io/ota/candidate.json` | the candidate while one is out, otherwise the latest final release |

- When the address answers 404 (no final release yet, or the file is missing), the device shows "No update
  available".
- A candidate is in the file only after the site run, which comes after it was installed by hand and passed its first
  checks ([RELEASING.md](RELEASING.md#2-release-candidate)). GitHub Pages caches the file for up to 10 minutes, so a
  new or withdrawn candidate reaches devices within that time.
- **Leaving the channel:** turn the setting off. The device keeps the candidate it runs and is offered the next final
  release that is newer, normally the final of the same number. An older version is never offered over Wi-Fi.
- **Going back to an older version:** a USB install, which erases the Bluetooth pairings and the keys of protected
  books. Settings → System → SD Card Firmware Update also takes an older `crossmono-<version>-papermono.bin`: it checks
  the image, not the version (`src/network/FirmwareFlasher.cpp:115`). We have not tested that path for going back.

### Version order

Major, then minor, then patch; a higher number wins. For the same three numbers:

`X.Y.Z-dev+<sha>` < `X.Y.Z-rc.N` < `X.Y.Z`, with candidates ordered by `N` as a number.

| Device runs | Release | Offered? |
|---|---|---|
| `0.2.1` | `0.2.2` | yes |
| `0.2.2` | `0.2.2` | no: the same |
| `0.2.2` | `0.2.1` | no: older |
| `0.2.2` | `0.3.0-rc.1` | yes |
| `0.3.0-rc.1` | `0.3.0-rc.2` | yes |
| `0.3.0-rc.2` | `0.3.0-rc.1` | no: older |
| `0.3.0-rc.9` | `0.3.0-rc.10` | yes: by number, not as text |
| `0.3.0-rc.2` | `0.3.0` | yes: the final is newer than its candidates |
| `0.3.0` | `0.3.0-rc.2` | no: older |
| `0.3.0-rc.1` | `0.2.2` | no: older |
| `0.3.0-dev+3f2a1c9` | `0.3.0-rc.1`, `0.3.0` | yes: a development build comes before its release |
| `0.3.0-dev+3f2a1c9` | `0.2.2` | no: older |
| any | a tag that is not `X.Y.Z` or `X.Y.Z-rc.N` | never |

The candidate rows need the channel: with the setting off, the updater never sees a candidate.

Rules that follow from this:

- Two development builds of the same version have no order between them. They are never released, so the updater does
  not meet that case.
- To test the OTA path with a candidate, see [RELEASING.md](RELEASING.md#testing-ota-with-a-candidate).
- A fix for an older line (for example `0.1.5` after `0.2.0`) must be published with "Set as latest release"
  turned off, or every device on `0.2.x` is told to look at an older release.

### 0.2.1 and older

They have no channel and read `releases/latest` only. They compare the three numbers, and when those are equal they
take the release as newer if the running version contains `-rc`. So `0.2.1-rc.1` is offered `0.2.1`, and a
development build is not offered the release with its own number.

## Asset names and the board tag

- OTA image: `crossmono-<version>-papermono.bin`. Full image: `crossmono-<version>-papermono-full.bin`. Licence
  file: `crossmono-<version>-LICENSE.txt`. All assets: [RELEASING.md](RELEASING.md#what-the-workflow-produces).
- The board tag stays `papermono` (`src/network/FirmwareBoardTag.cpp:19`), embedded as
  `CROSSPOINT-BOARD-V1:papermono;` (line 50). The OTA asset suffix buffer allows board names up to 18 characters
  (`src/network/OtaUpdater.cpp:44`); `assetName` is 48 bytes (line 49), enough for `crossmono-<tag>-papermono.bin`
  with tags up to 23 characters. `mono::formatAssetName` (`src/mono/OtaRelease.h`) refuses a longer name, so the
  device reports no update instead of matching a cut-off name.
- Because the tag is shared, the board-tag check does not stop a CrossMono app image on a CrossPoint device, or the
  other way round. The size check still applies: CrossPoint's SD flasher rejects an image larger than the
  device's app slot as `TOO_LARGE` (`src/network/FirmwareFlasher.cpp:125-129`), and a CrossPoint device has
  6,553,600-byte slots. Once a CrossMono image passes that size, it can only be installed with a full flash. The
  partition tables differ ([ADR 0005](docs/decisions/0005-partitions.md)), which is why the first install is
  always a full flash.

## CHANGELOG

`CHANGELOG.md` follows [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/):

```markdown
## [Unreleased]

## [0.1.0] - 2026-MM-DD

### Added
### Changed
### Fixed
### Upstream
- CrossPoint base: 2.0.0 (`<commit>`)
- FreeInk SDK: `<commit>`
- Notable upstream changes in this release
```

Use the standard sections (Added, Changed, Deprecated, Removed, Fixed, Security) as needed. **Upstream** is always
present.

Each tag, release candidates included, has its own section named exactly as the tag (`## [0.1.0-rc.1] - …`). The
release workflow publishes that section as the release notes (`scripts/mono/changelog.py`) and stops when it is
missing, has no date or has no **Upstream** block. Use full URLs inside a section: the release page does not resolve
links relative to the repository.
