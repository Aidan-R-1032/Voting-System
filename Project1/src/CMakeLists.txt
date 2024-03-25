cmake_minimum_required(VERSION 3.14)

project(VotingSystem)

enable_testing()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

set(PROJECT_SOURCES
    ElectionFileReader.cc
    OPL.cc
    CPL.cc
    IElectionDataType.h
)

add_executable(tests tests.cc ${PROJECT_SOURCES})

target_link_libraries(tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)

target_include_directories(tests PRIVATE ${PROJECT_SOURCE_DIR})
