cmake_minimum_required(VERSION 3.14)

project(gtests)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1  # Можно заменить на нужную версию, например v1.14.0
)


set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(vector_tests vector_tests.cpp)
set_target_properties(vector_tests PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_link_libraries(vector_tests PRIVATE GTest::gtest_main)

add_executable(list_tests list_tests.cpp)
set_target_properties(list_tests PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_link_libraries(list_tests PRIVATE GTest::gtest_main)
