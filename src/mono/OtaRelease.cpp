#include "OtaRelease.h"

#include "CrossPointSettings.h"

namespace mono {

const char* otaReleaseUrl() { return channelUrl(SETTINGS.releaseCandidates != 0); }

}  // namespace mono
