include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(unit_tests
  test_custom_allocator.cpp
)

target_compile_features(unit_tests PRIVATE cxx_std_20)
target_link_libraries(unit_tests PRIVATE CustomAllocatorInterfaceLib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
