#include <HalStorage.h>
#include <PersistableStore.h>
#include <gtest/gtest.h>

// A power cut while a PersistableStore is saved: CrossPoint's store on the SDK's SDCardManager, with its fake card.

namespace {

constexpr char FILE_PATH[] = "/.crosspoint/settings.json";
constexpr char BACKUP_PATH[] = "/.crosspoint/settings.json.bak";
constexpr int DEFAULT_SIZE = 14;

class Settings : public PersistableStore<Settings> {
  friend class PersistableStore<Settings>;
  Settings() = default;
  static const char* getFilePath() { return FILE_PATH; }
  void toJson(JsonDocument& doc) const {
    doc["size"] = size;
    doc["theme"] = theme;
  }
  bool fromJson(JsonVariantConst doc) {
    size = doc["size"] | DEFAULT_SIZE;
    theme = doc["theme"] | 0;
    return true;
  }

 public:
  int size = DEFAULT_SIZE;
  int theme = 0;
};

class StoreBackupTest : public testing::Test {
 protected:
  void SetUp() override {
    ASSERT_TRUE(Storage.begin());
    fakeSd::filesMode = true;
    fakeSd::files.clear();
    fakeSd::cutAfter = 0;
    restart();
  }

  // The memory is gone, the card stays.
  static void restart() {
    fakeSd::cutAfter = 0;
    fakeSd::mutation = 0;
    fakeSd::openWriters = 0;
    loggedErrors = 0;
    settings().size = DEFAULT_SIZE;
    settings().theme = 0;
  }

  static Settings& settings() { return Settings::getInstance(); }

  static bool save(const int size, const int theme) {
    settings().size = size;
    settings().theme = theme;
    return settings().saveToFile();
  }

  // The number of times a save that replaces a file changes the card.
  static unsigned stepsOfASave() {
    EXPECT_TRUE(save(12, 5));
    fakeSd::mutation = 0;
    EXPECT_TRUE(save(18, 5));
    return fakeSd::mutation;
  }
};

TEST_F(StoreBackupTest, NoPowerCutLosesTheSettings) {
  const unsigned steps = stepsOfASave();
  ASSERT_GE(steps, 5u);
  bool sawOnlyTheBackup = false;

  for (unsigned cut = 1; cut <= steps; ++cut) {
    SCOPED_TRACE("power cut after step " + std::to_string(cut));
    fakeSd::files.clear();
    restart();
    ASSERT_TRUE(save(12, 5));

    fakeSd::mutation = 0;
    fakeSd::cutAfter = cut;
    EXPECT_THROW(save(18, 5), unsigned);
    sawOnlyTheBackup |= !fakeSd::files.count(FILE_PATH) && fakeSd::files.count(BACKUP_PATH);

    restart();
    EXPECT_TRUE(settings().loadFromFile());
    EXPECT_TRUE(settings().size == 12 || settings().size == 18) << settings().size;
    EXPECT_EQ(settings().theme, 5);

    // The next change of a setting keeps the others, and leaves no backup behind.
    const int size = settings().size;
    ASSERT_TRUE(save(size, 6));
    EXPECT_FALSE(fakeSd::files.count(BACKUP_PATH));
    restart();
    EXPECT_TRUE(settings().loadFromFile());
    EXPECT_EQ(settings().size, size);
    EXPECT_EQ(settings().theme, 6);
  }
  EXPECT_TRUE(sawOnlyTheBackup) << "the SDK saves in another way now; look at this test and at readDocFromFile() again";
}

TEST_F(StoreBackupTest, TheFirstStartHasNoFileAndNoError) {
  EXPECT_FALSE(settings().loadFromFile());
  EXPECT_EQ(settings().size, DEFAULT_SIZE);
  EXPECT_EQ(loggedErrors, 0u);
}

TEST_F(StoreBackupTest, TheFileIsReadBeforeItsBackup) {
  fakeSd::files[FILE_PATH] = R"({"size":18,"theme":5})";
  fakeSd::files[BACKUP_PATH] = R"({"size":12,"theme":5})";
  EXPECT_TRUE(settings().loadFromFile());
  EXPECT_EQ(settings().size, 18);
}

TEST_F(StoreBackupTest, ABrokenBackupGivesTheDefaults) {
  for (const char* content : {"", "{\"size\":"}) {
    SCOPED_TRACE(content);
    fakeSd::files[BACKUP_PATH] = content;
    restart();
    EXPECT_FALSE(settings().loadFromFile());
    EXPECT_EQ(settings().size, DEFAULT_SIZE);
    EXPECT_EQ(loggedErrors, 1u);
  }
}

}  // namespace
