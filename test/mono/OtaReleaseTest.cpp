#include <ReleaseJsonParser.h>
#include <gtest/gtest.h>

#include <string>

#include "mono/OtaRelease.h"

namespace {

// The size of OtaUpdater.cpp's assetName buffer. ReleaseJsonParser keeps asset names in buffers of the same size.
constexpr size_t ASSET_NAME_SIZE = 48;
constexpr char SUFFIX[] = "-papermono";

// A release as GitHub's API returns it, cut down to the fields the parser reads and a few it skips.
std::string releaseJson(const std::string& tag) {
  const std::string download = "https://github.com/nandanito/crossmono/releases/download/" + tag + "/";
  return R"({"url":"https://api.github.com/repos/nandanito/crossmono/releases/1","tag_name":")" + tag +
         R"(","prerelease":false,"assets":[)"
         R"({"name":"crosspoint-)" +
         tag + R"(-papermono.bin","uploader":{"login":"x"},"size":111,"browser_download_url":")" + download +
         R"(crosspoint.bin"},)"
         R"({"name":"crossmono-)" +
         tag + R"(-papermono-full.bin","uploader":{"login":"x"},"size":222,"browser_download_url":")" + download +
         R"(full.bin"},)"
         R"({"name":"crossmono-)" +
         tag + R"(-papermono.bin","uploader":{"login":"x"},"size":5387152,"browser_download_url":")" + download +
         R"(ota.bin"},)"
         R"({"name":"crossmono-)" +
         tag + R"(-papermono.elf","uploader":{"login":"x"},"size":333,"browser_download_url":")" + download +
         R"(app.elf"}],"tarball_url":null})";
}

}  // namespace

TEST(OtaRelease, DefaultUrlIsTheLatestCrossMonoRelease) {
  EXPECT_STREQ(CROSSMONO_OTA_RELEASE_URL, "https://api.github.com/repos/nandanito/crossmono/releases/latest");
}

TEST(OtaRelease, FormatsTheAssetName) {
  char name[ASSET_NAME_SIZE];
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), "0.1.0", SUFFIX));
  EXPECT_STREQ(name, "crossmono-0.1.0-papermono.bin");
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), "0.1.0-rc.1", SUFFIX));
  EXPECT_STREQ(name, "crossmono-0.1.0-rc.1-papermono.bin");
}

TEST(OtaRelease, LongestTagThatFitsIs23Characters) {
  const std::string tag = "123.456.789-rc.12345678";
  ASSERT_EQ(tag.size(), 23u);
  char name[ASSET_NAME_SIZE];
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), tag.c_str(), SUFFIX));
  EXPECT_EQ(std::string(name), "crossmono-" + tag + "-papermono.bin");
  EXPECT_EQ(std::string(name).size(), ASSET_NAME_SIZE - 1);
}

TEST(OtaRelease, NameThatDoesNotFitIsLeftEmpty) {
  char name[ASSET_NAME_SIZE];
  name[0] = 'x';
  EXPECT_FALSE(mono::formatAssetName(name, sizeof(name), "123.456.789-rc.123456789", SUFFIX));
  EXPECT_STREQ(name, "");
}

TEST(OtaRelease, ZeroSizeBufferIsNotWritten) {
  char name = 'x';
  EXPECT_FALSE(mono::formatAssetName(&name, 0, "0.1.0", SUFFIX));
  EXPECT_EQ(name, 'x');
}

TEST(OtaRelease, ParserFindsTheCrossMonoAppImage) {
  ReleaseJsonParser parser;
  char name[ASSET_NAME_SIZE];
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), "0.1.0-rc.1", SUFFIX));
  parser.setFirmwareAssetName(name);
  const std::string json = releaseJson("0.1.0-rc.1");
  parser.feed(json.data(), json.size());

  ASSERT_TRUE(parser.foundTag());
  EXPECT_STREQ(parser.getTagName(), "0.1.0-rc.1");
  ASSERT_TRUE(parser.foundFirmware());
  EXPECT_EQ(parser.getFirmwareSize(), 5387152u);
  EXPECT_STREQ(parser.getFirmwareUrl(), "https://github.com/nandanito/crossmono/releases/download/0.1.0-rc.1/ota.bin");
}

TEST(OtaRelease, ParserMatchesTheLongestName) {
  const std::string tag = "123.456.789-rc.12345678";
  ReleaseJsonParser parser;
  char name[ASSET_NAME_SIZE];
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), tag.c_str(), SUFFIX));
  parser.setFirmwareAssetName(name);
  const std::string json = releaseJson(tag);
  parser.feed(json.data(), json.size());

  ASSERT_TRUE(parser.foundFirmware());
  EXPECT_EQ(parser.getFirmwareSize(), 5387152u);
}

TEST(OtaRelease, EmptyNameMatchesNoAsset) {
  ReleaseJsonParser parser;
  char name[ASSET_NAME_SIZE];
  ASSERT_FALSE(mono::formatAssetName(name, sizeof(name), "123.456.789-rc.123456789", SUFFIX));
  parser.setFirmwareAssetName(name);
  const std::string json = releaseJson("0.1.0");
  parser.feed(json.data(), json.size());

  EXPECT_TRUE(parser.foundTag());
  EXPECT_FALSE(parser.foundFirmware());
}

TEST(OtaRelease, CandidateUrlIsTheSiteChannelFile) {
  EXPECT_STREQ(CROSSMONO_OTA_CANDIDATE_URL, "https://crossmono.github.io/ota/candidate.json");
  EXPECT_STREQ(mono::channelUrl(false), CROSSMONO_OTA_RELEASE_URL);
  EXPECT_STREQ(mono::channelUrl(true), CROSSMONO_OTA_CANDIDATE_URL);
}

// The channel file as the site's publish run writes it (crossmono.github.io scripts/publish-firmware.sh).
TEST(OtaRelease, ParserReadsTheChannelFile) {
  ReleaseJsonParser parser;
  char name[ASSET_NAME_SIZE];
  ASSERT_TRUE(mono::formatAssetName(name, sizeof(name), "0.3.0-rc.1", SUFFIX));
  parser.setFirmwareAssetName(name);
  const std::string json = R"({
  "tag_name": "0.3.0-rc.1",
  "assets": [
    {
      "name": "crossmono-0.3.0-rc.1-papermono.bin",
      "browser_download_url": "https://github.com/nandanito/crossmono/releases/download/0.3.0-rc.1/crossmono-0.3.0-rc.1-papermono.bin",
      "size": 5360960
    }
  ]
}
)";
  parser.feed(json.data(), json.size());

  ASSERT_TRUE(parser.foundTag());
  EXPECT_STREQ(parser.getTagName(), "0.3.0-rc.1");
  ASSERT_TRUE(parser.foundFirmware());
  EXPECT_EQ(parser.getFirmwareSize(), 5360960u);
  EXPECT_STREQ(
      parser.getFirmwareUrl(),
      "https://github.com/nandanito/crossmono/releases/download/0.3.0-rc.1/crossmono-0.3.0-rc.1-papermono.bin");
}

namespace {

struct Offer {
  const char* current;
  const char* release;
  bool offered;
};

}  // namespace

// The table in VERSIONING.md, "Version order", row by row.
TEST(MonoOtaVersion, VersioningTable) {
  const Offer rows[] = {
      {"0.2.1", "0.2.2", true},
      {"0.2.2", "0.2.2", false},
      {"0.2.2", "0.2.1", false},
      {"0.2.2", "0.3.0-rc.1", true},
      {"0.3.0-rc.1", "0.3.0-rc.2", true},
      {"0.3.0-rc.2", "0.3.0-rc.1", false},
      {"0.3.0-rc.9", "0.3.0-rc.10", true},
      {"0.3.0-rc.2", "0.3.0", true},
      {"0.3.0", "0.3.0-rc.2", false},
      {"0.3.0-rc.1", "0.2.2", false},
      {"0.3.0-dev+3f2a1c9", "0.3.0-rc.1", true},
      {"0.3.0-dev+3f2a1c9", "0.3.0", true},
      {"0.3.0-dev+3f2a1c9", "0.2.2", false},
  };
  for (const auto& row : rows) {
    EXPECT_EQ(mono::isNewerVersion(row.release, row.current), row.offered) << row.current << " -> " << row.release;
  }
}

TEST(MonoOtaVersion, NumbersCompareAsNumbers) {
  EXPECT_TRUE(mono::isNewerVersion("0.10.0", "0.9.0"));
  EXPECT_FALSE(mono::isNewerVersion("0.9.0", "0.10.0"));
  EXPECT_TRUE(mono::isNewerVersion("1.0.0", "0.99.99"));
  EXPECT_TRUE(mono::isNewerVersion("0.2.10", "0.2.9"));
  EXPECT_TRUE(mono::isNewerVersion("0.3.0-rc.1", "0.2.9"));
  EXPECT_FALSE(mono::isNewerVersion("0.2.9", "0.3.0-rc.1"));
  EXPECT_TRUE(mono::isNewerVersion("0.3.0-rc.100", "0.3.0-rc.99"));
}

TEST(MonoOtaVersion, CandidatesBeforeTheirRelease) {
  EXPECT_TRUE(mono::isNewerVersion("0.2.2", "0.2.2-rc.1"));
  EXPECT_FALSE(mono::isNewerVersion("0.2.2-rc.1", "0.2.2"));
  EXPECT_FALSE(mono::isNewerVersion("0.2.2-rc.1", "0.2.2-rc.1"));
}

// Development builds: before their own candidates and release; two of the same version have no order.
TEST(MonoOtaVersion, DevelopmentBuilds) {
  EXPECT_TRUE(mono::isNewerVersion("0.2.2-rc.1", "0.2.2-dev+9559dff"));
  EXPECT_TRUE(mono::isNewerVersion("0.2.3", "0.2.2-dev+unknown"));
  EXPECT_FALSE(mono::isNewerVersion("0.2.1", "0.2.2-dev+9559dff"));
  EXPECT_FALSE(mono::isNewerVersion("0.2.2-dev+aaaaaaa", "0.2.2-dev+bbbbbbb")) << "a tag is never a development build";
  EXPECT_FALSE(mono::isNewerVersion("0.2.2-dev+9559dff", "0.2.1"));
}

// A tag the updater cannot read is never offered; neither is anything to a running version it cannot read.
TEST(MonoOtaVersion, UnreadableVersionsAreNeverNewer) {
  const char* tags[] = {
      "",
      "v0.3.0",
      "0.3",
      "0.3.0.1",
      "0.3.0-",
      "0.3.0-rc",
      "0.3.0-rc.",
      "0.3.0-rc.0",
      "0.3.0-rc.01",
      "0.3.0-rc.1a",
      "0.3.0-RC.1",
      "0.3.0-beta.1",
      "0.3.0rc",
      "0.3.0+build",
      " 0.3.0",
      "0.3.0 ",
      "+1.0.0",
      "-1.0.0",
      "1..0",
      "1.0.0-rc.-1",
      "1234567890.0.0",
      "0.3.0-rc.1234567890",
      "0.3.0-dev+abc",
      "0.3.0-rc.1+x",
  };
  for (const char* tag : tags) {
    EXPECT_FALSE(mono::isNewerVersion(tag, "0.2.2")) << "tag \"" << tag << "\"";
  }
  EXPECT_FALSE(mono::isNewerVersion(nullptr, "0.2.2"));

  const char* running[] = {"", "v0.2.2", "0.2", "0.2.2-dev", "0.2.2-dev+", "0.2.2-dev+abc-1", "0.2.2-rc.0", "x"};
  for (const char* current : running) {
    EXPECT_FALSE(mono::isNewerVersion("9.9.9", current)) << "running \"" << current << "\"";
  }
  EXPECT_FALSE(mono::isNewerVersion("9.9.9", nullptr));
}

TEST(MonoOtaVersion, NineDigitsAreRead) {
  EXPECT_TRUE(mono::isNewerVersion("999999999.0.0", "999999998.0.0"));
  EXPECT_TRUE(mono::isNewerVersion("0.3.0-rc.999999999", "0.3.0-rc.999999998"));
}
