# CMake generated Testfile for 
# Source directory: /home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing
# Build directory: /home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(BasicTests "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/build/test_basic")
set_tests_properties(BasicTests PROPERTIES  LABELS "unit;basic" PASS_REGULAR_EXPRESSION "All basic tests passed" TIMEOUT "10" _BACKTRACE_TRIPLES "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;30;add_test;/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;0;")
add_test(AdvancedTests "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/build/test_advanced")
set_tests_properties(AdvancedTests PROPERTIES  LABELS "unit;advanced" PASS_REGULAR_EXPRESSION "All advanced tests passed" TIMEOUT "10" _BACKTRACE_TRIPLES "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;31;add_test;/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;0;")
add_test(DivisionByZeroTest "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/build/test_division_by_zero")
set_tests_properties(DivisionByZeroTest PROPERTIES  LABELS "edge-case" WILL_FAIL "TRUE" _BACKTRACE_TRIPLES "/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;51;add_test;/home/mishrashardendu22/Coding_Stuff_Fedora/Dev/Personal-Project/CMake/09-testing/CMakeLists.txt;0;")
