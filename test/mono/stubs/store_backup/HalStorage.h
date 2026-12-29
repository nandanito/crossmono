#pragma once

#include <ArduinoJson.h>
#include <SDCardManager.h>

#include <string>

// The SDK's fake String is a std::string, which ArduinoJson can write to.
ARDUINOJSON_BEGIN_PRIVATE_NAMESPACE
template <>
class Writer<String, void> : public Writer<std::string> {
 public:
  explicit Writer(String& text) : Writer<std::string>(text) {}
};
ARDUINOJSON_END_PRIVATE_NAMESPACE

// Arduino's name for it, which the fake String does not have.
#define isEmpty empty

// The calls that PersistableStore makes, passed to the SDK's real SDCardManager as lib/hal does.
class HalStorage {
 public:
  static HalStorage& getInstance() {
    static HalStorage instance;
    return instance;
  }

  bool begin() { return card.begin(); }
  bool mkdir(const char* path) { return card.mkdir(path); }
  bool exists(const char* path) { return card.exists(path); }
  String readFile(const char* path) { return card.readFile(path); }
  bool writeFile(const char* path, const String& content) { return card.writeFile(path, content); }

 private:
  SDCardManager card;
};

#define Storage HalStorage::getInstance()
