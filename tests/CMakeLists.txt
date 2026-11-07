add_executable(tests)

target_sources(tests
  PRIVATE
    test.cpp
)

target_link_libraries(tests
  PRIVATE
    MyLibrary
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)