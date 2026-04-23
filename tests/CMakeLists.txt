add_executable(test_process test_process.c)
target_include_directories(test_process PRIVATE ${CMAKE_SOURCE_DIR}/src)
add_test(NAME ProcessLogicTests COMMAND test_process)
