add_executable(test_cpu
    test_cpu.cpp
)
target_link_libraries(test_cpu PRIVATE
    test_common
    Qt6::Test
)
target_include_directories(test_cpu PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests/common
)

add_test(NAME test_cpu COMMAND test_cpu)
