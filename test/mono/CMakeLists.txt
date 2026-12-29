# CrossMono host tests. test/CMakeLists.txt includes this file with one line;
# add our tests here, not there.
find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_test(NAME mono_partitions COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_partitions.py)
add_test(NAME mono_size_gate COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_size_gate.py)
add_test(NAME mono_version_flags COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_version_flags.py)
add_test(NAME mono_flash_slots COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_flash_slots.py)
add_test(NAME mono_make_logo COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_make_logo.py)
add_test(NAME mono_package_release COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_package_release.py)
add_test(NAME mono_changelog COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_changelog.py)
add_test(NAME mono_release_license COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_release_license.py)
add_test(NAME mono_stack_budget COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/test_stack_budget.py)

add_executable(MonoOtaReleaseTest
  OtaReleaseTest.cpp
  ${REPO_ROOT}/lib/JsonParser/ReleaseJsonParser.cpp
  ${REPO_ROOT}/freeink-sdk/libs/network/JsonSax/src/StreamingJsonParser.cpp
)

target_include_directories(MonoOtaReleaseTest PRIVATE
  ${REPO_ROOT}/src
  ${REPO_ROOT}/lib/JsonParser
  ${REPO_ROOT}/freeink-sdk/libs/network/JsonSax/include
)

target_link_libraries(MonoOtaReleaseTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoOtaReleaseTest)

add_executable(MonoModelTest ModelTest.cpp)

target_include_directories(MonoModelTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoModelTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoModelTest)

add_executable(MonoKeyChordTest KeyChordTest.cpp)

target_include_directories(MonoKeyChordTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoKeyChordTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoKeyChordTest)

add_executable(MonoCuesTest CuesTest.cpp)

target_include_directories(MonoCuesTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoCuesTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoCuesTest)

add_executable(MonoPowerReleaseTest PowerReleaseTest.cpp)

target_include_directories(MonoPowerReleaseTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoPowerReleaseTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoPowerReleaseTest)

add_executable(MonoNavBarPolicyTest NavBarPolicyTest.cpp)

target_include_directories(MonoNavBarPolicyTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoNavBarPolicyTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoNavBarPolicyTest)

add_executable(MonoCleanRefreshTest CleanRefreshTest.cpp)

target_include_directories(MonoCleanRefreshTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoCleanRefreshTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoCleanRefreshTest)

add_executable(MonoLinkPageTest LinkPageTest.cpp)

target_include_directories(MonoLinkPageTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoLinkPageTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoLinkPageTest)

add_executable(MonoThemeSwitchTest ThemeSwitchTest.cpp)

target_include_directories(MonoThemeSwitchTest PRIVATE ${REPO_ROOT}/src)

target_link_libraries(MonoThemeSwitchTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoThemeSwitchTest)

# CrossPoint's tests declare ArduinoJson too. The first declaration wins, and that is this one, so it takes the version
# from platformio.ini.
file(STRINGS ${REPO_ROOT}/platformio.ini ARDUINOJSON_LINE REGEX "bblanchon/ArduinoJson @ [0-9]" LIMIT_COUNT 1)
string(REGEX MATCH "[0-9]+[.][0-9]+[.][0-9]+" ARDUINOJSON_VERSION "${ARDUINOJSON_LINE}")
if(NOT ARDUINOJSON_VERSION)
  message(FATAL_ERROR "No ArduinoJson version found in platformio.ini")
endif()
FetchContent_Declare(arduinojson GIT_REPOSITORY https://github.com/bblanchon/ArduinoJson.git
                     GIT_TAG v${ARDUINOJSON_VERSION} SOURCE_SUBDIR no-build)
FetchContent_MakeAvailable(arduinojson)

set(SD_CARD_MANAGER_DIR ${REPO_ROOT}/freeink-sdk/libs/hardware/SDCardManager)

add_executable(MonoStoreBackupTest
  StoreBackupTest.cpp
  ${REPO_ROOT}/lib/Serialization/PersistableStore.cpp
  ${SD_CARD_MANAGER_DIR}/src/SDCardManager.cpp
)

target_include_directories(MonoStoreBackupTest PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/stubs/store_backup
  ${SD_CARD_MANAGER_DIR}/test/host/stubs
  ${SD_CARD_MANAGER_DIR}/include
  ${REPO_ROOT}/lib/Serialization
)

target_include_directories(MonoStoreBackupTest SYSTEM PRIVATE ${arduinojson_SOURCE_DIR}/src)

target_link_libraries(MonoStoreBackupTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(MonoStoreBackupTest)
