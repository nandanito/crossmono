#pragma once

#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstring>

// The release the updater reads (ADR 0009, ADR 0016). releases/latest never returns a pre-release. With Release
// Candidates on, the updater reads the site's channel file instead: the publish run writes it in the shape of a GitHub
// release, naming the candidate while one is out and the latest final release otherwise. A local build can point
// either one elsewhere with build_src_flags in platformio.local.ini (RELEASING.md):
//   -DCROSSMONO_OTA_RELEASE_URL=\"https://api.github.com/repos/nandanito/crossmono/releases/tags/0.1.0-rc.1\"
#ifndef CROSSMONO_OTA_RELEASE_URL
#define CROSSMONO_OTA_RELEASE_URL "https://api.github.com/repos/nandanito/crossmono/releases/latest"
#endif
#ifndef CROSSMONO_OTA_CANDIDATE_URL
#define CROSSMONO_OTA_CANDIDATE_URL "https://crossmono.github.io/ota/candidate.json"
#endif

namespace mono {

inline const char* channelUrl(const bool releaseCandidates) {
  return releaseCandidates ? CROSSMONO_OTA_CANDIDATE_URL : CROSSMONO_OTA_RELEASE_URL;
}

// channelUrl() for the Release Candidates setting (OtaRelease.cpp).
const char* otaReleaseUrl();

// Writes the OTA asset name "crossmono-<tag><suffix>.bin"; `suffix` is "-<board tag>". When the name does not fit,
// returns false and leaves `out` empty, so it matches no asset instead of a truncated one.
inline bool formatAssetName(char* out, const size_t outSize, const char* tag, const char* suffix) {
  if (outSize == 0) return false;
  const int len = snprintf(out, outSize, "crossmono-%s%s.bin", tag, suffix);
  if (len < 0 || static_cast<size_t>(len) >= outSize) {
    out[0] = '\0';
    return false;
  }
  return true;
}

namespace version_detail {

enum Stage { DEVELOPMENT, CANDIDATE, RELEASE };

struct Version {
  unsigned long major = 0;
  unsigned long minor = 0;
  unsigned long patch = 0;
  Stage stage = RELEASE;
  unsigned long rc = 0;
};

// Reads 1 to 9 decimal digits.
inline bool readNumber(const char*& s, unsigned long& out) {
  int digits = 0;
  out = 0;
  for (; *s >= '0' && *s <= '9'; ++s) {
    if (++digits > 9) return false;
    out = out * 10 + static_cast<unsigned long>(*s - '0');
  }
  return digits > 0;
}

inline bool skip(const char*& s, const char* text) {
  const size_t len = std::strlen(text);
  if (std::strncmp(s, text, len) != 0) return false;
  s += len;
  return true;
}

// Accepts "X.Y.Z", "X.Y.Z-rc.N" (N from 1, no leading zero, as package_release.py's tag rule) and, with
// `allowDevelopment`, "X.Y.Z-dev+<letters or digits>" (version_flags.py). Nothing else.
inline bool parse(const char* s, const bool allowDevelopment, Version& out) {
  if (s == nullptr || !readNumber(s, out.major) || !skip(s, ".") || !readNumber(s, out.minor) || !skip(s, ".") ||
      !readNumber(s, out.patch)) {
    return false;
  }
  if (*s == '\0') {
    out.stage = RELEASE;
    return true;
  }
  if (skip(s, "-rc.")) {
    out.stage = CANDIDATE;
    return *s != '0' && readNumber(s, out.rc) && *s == '\0';
  }
  if (allowDevelopment && skip(s, "-dev+")) {
    out.stage = DEVELOPMENT;
    if (*s == '\0') return false;
    for (; *s != '\0'; ++s) {
      if (!std::isalnum(static_cast<unsigned char>(*s))) return false;
    }
    return true;
  }
  return false;
}

}  // namespace version_detail

// True when the release tag `candidate` is newer than the running version `current` (VERSIONING.md, "Version
// order"): X.Y.Z-dev+<sha> < X.Y.Z-rc.N < X.Y.Z, candidates by N. A string either side cannot read is never newer.
inline bool isNewerVersion(const char* candidate, const char* current) {
  version_detail::Version a;
  version_detail::Version b;
  if (!version_detail::parse(candidate, false, a) || !version_detail::parse(current, true, b)) return false;
  if (a.major != b.major) return a.major > b.major;
  if (a.minor != b.minor) return a.minor > b.minor;
  if (a.patch != b.patch) return a.patch > b.patch;
  if (a.stage != b.stage) return a.stage > b.stage;
  return a.rc > b.rc;
}

}  // namespace mono
