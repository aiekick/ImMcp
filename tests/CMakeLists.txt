cmake_minimum_required(VERSION 3.20)

# the logic tests of immcp : one executable, one ctest by test
project(immcp_tests CXX)

add_executable(immcp_tests immcp_tests.cpp)
target_link_libraries(immcp_tests PRIVATE immcp)
set_target_properties(immcp_tests PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF FOLDER Tests/immcp)

add_test(Test_ImMcp_Recorder_LastFrame "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_LastFrame")
add_test(Test_ImMcp_Recorder_ItemInfo "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_ItemInfo")
add_test(Test_ImMcp_Recorder_FindItem "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_FindItem")
add_test(Test_ImMcp_Recorder_VisibleFirst "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_VisibleFirst")
add_test(Test_ImMcp_Recorder_ParseTarget "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_ParseTarget")
add_test(Test_ImMcp_Recorder_PartialLabel "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Recorder_PartialLabel")
add_test(Test_ImMcp_Input_Click "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Input_Click")
add_test(Test_ImMcp_Input_Drag "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Input_Drag")
add_test(Test_ImMcp_Input_Wheel "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Input_Wheel")
add_test(Test_ImMcp_Input_Key "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Input_Key")
add_test(Test_ImMcp_Input_Button "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Input_Button")
add_test(Test_ImMcp_Logs_Order "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Logs_Order")
add_test(Test_ImMcp_Logs_Filter "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Logs_Filter")
add_test(Test_ImMcp_Logs_Bounded "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Logs_Bounded")
add_test(Test_ImMcp_Logs_CoutCapture "${CMAKE_CURRENT_BINARY_DIR}/immcp_tests" "Test_ImMcp_Logs_CoutCapture")
