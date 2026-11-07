add_test([=[HelloTest.BasicAssertions]=]  /Users/eliaszayat/Documents/AppDev/VGB/build/tests/tests [==[--gtest_filter=HelloTest.BasicAssertions]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[HelloTest.BasicAssertions]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[/Users/eliaszayat/Documents/AppDev/VGB/tests/test.cpp:3]==]
    WORKING_DIRECTORY [==[/Users/eliaszayat/Documents/AppDev/VGB/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
set(tests_TESTS [==[HelloTest.BasicAssertions]==])
