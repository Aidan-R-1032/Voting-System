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

add_executable(tests tests.cc) 

target_link_libraries(tests PRIVATE gtest_main) 

include(GoogleTest)
gtest_discover_tests(tests)
