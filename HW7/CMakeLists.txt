cmake_minimum_required(VERSION 3.14)

project(gtests)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1
)


FetchContent_MakeAvailable(googletest)

add_executable(containers_tests
    vector_tests.cpp
    list_tests.cpp
)
set_target_properties(containers_tests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_link_libraries(containers_tests PRIVATE GTest::gtest_main)
