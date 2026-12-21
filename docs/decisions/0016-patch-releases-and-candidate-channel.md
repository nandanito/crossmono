# 0016. Patch releases carry upstream syncs; an opt-in candidate channel

- Status: Accepted
- Date: 2026-12-17

Amends [0004](0004-versioning.md) (what a patch release is, how versions compare) and [0009](0009-install.md) (where
updates come from). Line references are at `main` `7e0c9c0a`: CrossPoint base `67cd59b8` (2.1.0), FreeInk SDK
`f588436f`.

## Context

**A finished sync has no release number.** `main` has been on CrossPoint 2.1.0 since 2026-12-16 and passed its device
test. The latest release, 0.2.1, is on CrossPoint 2.0.0. The sync also fixes a rare crash in Check for Updates (a bug
in the Arduino framework's name lookup). [VERSIONING.md](../../VERSIONING.md) said that a patch release is fixes only
and a minor release is a roadmap milestone. A new CrossPoint base is neither, and the next milestone, 0.3.0, is weeks
away.

**Candidates reach few testers.** A release candidate is installed by hand over USB, which erases the Bluetooth
pairings and the keys of protected books. [0004](0004-versioning.md) planned an opt-in update channel for 0.3.0. But
a device can be offered a candidate only if the release it already runs has the channel, so a channel that arrives in
0.3.0 cannot bring anybody 0.3.0's own candidates.

**The update check cannot order two candidates.** `OtaUpdater::isUpdateNewer()` (`src/network/OtaUpdater.cpp:102-143`)
compares three numbers. When they are equal, it says "newer" if the *running* version contains `-rc`. Given candidate
tags, it would offer `0.3.0-rc.1` to a device on `0.3.0-rc.2`. CrossPoint's `develop` has a better comparison since
`ebccd997` (2026-12-16, `src/network/OtaVersion.h`), but it does not order two candidates either.

**GitHub has no "latest pre-release" address.** `releases/latest` skips pre-releases. The releases list
(`/repos/nandanito/crossmono/releases`) is an array, about 100 KB on 2026-12-17 with seven releases, and it carries
every release text. `ReleaseJsonParser` reads `tag_name` only at the top level of one object
(`lib/JsonParser/ReleaseJsonParser.cpp:69-76`), so it finds no tag in the array.

## Options considered

How to release what is on `main`:

1. **Wait and ship everything as 0.3.0.** No new rule. But the crash fix waits, and a report after 0.3.0 cannot tell
   "new CrossPoint" from "new interface".
2. **Call the sync 0.3.0** and move the interface to 0.4.0. It renumbers the roadmap and the records that name its
   milestones, for no gain.
3. **Release the sync as a patch, 0.2.2** (chosen), and widen the patch rule.

How a device finds a candidate:

1. **Read GitHub's releases list.** It needs a parser change in an upstream file and a 100 KB download that grows with
   each release. It would also offer a candidate the moment it is published, before anybody has installed it.
2. **A small JSON file on our site** (chosen), in the shape the parser already reads. It is written by the workflow that
   already publishes a release to the install page.

## Decision

**Patch releases.** Before 1.0 a minor release is a roadmap milestone. A patch release is everything between two
milestones: fixes, a CrossPoint sync, and small items that should not wait. Its CHANGELOG section says which.

**0.2.2** carries the CrossPoint 2.1.0 base with its crash fix, the fix for holding both keys during an upload over
plain HTTP, and the candidate channel. 0.3.0 stays the interface milestone, and its candidates are the first that the
channel brings to a device on a final release.

**Candidate channel.**

- A setting, **Release Candidates** (Off by default), next to Check for Updates. It is a switch, not a list of
  channels.
- Off: the device reads `releases/latest` on GitHub, as before. Nothing changes for a user who does not opt in.
- On: the device reads `https://crossmono.github.io/ota/candidate.json`. The file has the fields of a GitHub release
  that `ReleaseJsonParser` reads (`tag_name`, then `assets` with `name`, `browser_download_url`, `size`), and the
  download address is the asset on the GitHub release.
- The file names the candidate while one is out, and otherwise the latest final release. A device that stays on the
  channel therefore gets the finals too.
- The site's `publish-firmware` run writes the file, so a candidate is offered only after that run. The run comes after
  the candidate, installed by hand, has passed Install, boot and Check for Updates
  ([RELEASING.md](../../RELEASING.md#2-release-candidate)). Taking a candidate out of the file stops the offer.

**Version order.** For the same three numbers, `X.Y.Z-dev+<sha>` < `X.Y.Z-rc.N` < `X.Y.Z`, and candidates are ordered by
`N` as a number (`rc.10` is newer than `rc.9`). An older or equal version is never offered, and neither is a version
that the firmware cannot read. The table is in [VERSIONING.md](../../VERSIONING.md#how-the-updater-decides).

## Consequences

- Sync releases between milestones keep CrossMono close to CrossPoint, which 1.0.0 asks for anyway (at most one
  CrossPoint release behind).
- Replaces 0004's consequence that a development build is not offered the release with its own number: it is now.
  CrossPoint's `develop` does the same since `ebccd997`. At the next sync our comparison stays, because it also orders
  candidates.
- The comparison that decides about an update is our own code, in `src/mono/`, with a host test for each row of the
  table. A mistake there could offer a downgrade; nothing later in the update path checks for one.
- The channel depends on a second place, the site file. If it is missing, the device says "No update available".
- A candidate that does not boot leaves a tester with a USB install as the only way out, and the setting's documentation
  says so. The bootloader's rollback does not help: the Arduino framework marks a new image as valid before `setup()`
  runs (`cores/esp32/esp32-hal-misc.c:314-329` in Arduino 3.3.11), so a crash after that point does not bring the old
  image back. CrossPoint's recovery at power-on is off for the PaperMono (`src/main.cpp:762`). When only the update
  check is broken, Settings → System → SD Card Firmware Update still works.
- CrossPoint's downloader does not check TLS certificates (`src/network/HttpDownloader.cpp:29`, `setInsecure()`), for
  GitHub and so for this file too. The channel adds a second address under that condition; it does not change it.
- A Lite owner can follow the candidates without a USB install each time, which helps with
  [0013](0013-lite-untested-at-0-1-0.md).

## Sources

- `src/network/OtaUpdater.cpp:102-143`, `src/mono/OtaRelease.h`, `lib/JsonParser/ReleaseJsonParser.cpp:69-76`,
  `src/network/HttpDownloader.cpp:29` at `7e0c9c0a`
- CrossPoint `ebccd997` (crosspoint-reader#4827), `src/network/OtaVersion.h`
- `gh api repos/nandanito/crossmono/releases`, 99,910 bytes on 2026-12-17
- GitHub REST API, latest release: https://docs.github.com/en/rest/releases/releases#get-the-latest-release
- Semantic Versioning 2.0.0, precedence: https://semver.org/#spec-item-11
- `crossmono/crossmono.github.io` at `4e588bc`: `scripts/publish-firmware.sh`, `.github/workflows/publish-firmware.yml`
