add_test([=[opcodes.ld_r_n]=]  /Users/eliaszayat/Documents/AppDev/VGB/build/tests/tests [==[--gtest_filter=opcodes.ld_r_n]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[opcodes.ld_r_n]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[/Users/eliaszayat/Documents/AppDev/VGB/tests/test.cpp:4]==]
    WORKING_DIRECTORY [==[/Users/eliaszayat/Documents/AppDev/VGB/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[opcodes.ld_rr_nn]=]  /Users/eliaszayat/Documents/AppDev/VGB/build/tests/tests [==[--gtest_filter=opcodes.ld_rr_nn]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[opcodes.ld_rr_nn]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[/Users/eliaszayat/Documents/AppDev/VGB/tests/test.cpp:13]==]
    WORKING_DIRECTORY [==[/Users/eliaszayat/Documents/AppDev/VGB/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
set(tests_TESTS [==[opcodes.ld_r_n]==] [==[opcodes.ld_rr_nn]==])
