cmake_minimum_required(VERSION 3.14)

project(VotingSystem)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt5 COMPONENTS Widgets Core Gui REQUIRED)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(VotingSystem
    mainwindow.ui
    mainwindow.cpp
    main.cpp
    ElectionInitializer.cc
    terminalUI.cc
    ElectionFileReader.cc
    Party.cc
    CPL.cc
    OPL.cc
    MPO.cc
    MV.cc
    Candidate.cc
)
target_link_libraries(VotingSystem Qt5::Widgets Qt5::Core Qt5::Gui)

add_executable(tests 
    tests.cc 
    ElectionInitializer.cc
    terminalUI.cc
    ElectionFileReader.cc
    Party.cc
    CPL.cc
    OPL.cc
    MPO.cc
    MV.cc
    Candidate.cc
    mainwindow.cpp
)
target_link_libraries(tests gtest_main Qt5::Widgets Qt5::Core Qt5::Gui)
include(GoogleTest)
gtest_discover_tests(tests)

