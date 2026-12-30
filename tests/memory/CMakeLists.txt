add_executable(test_memory
    test_memory.cpp
)
target_link_libraries(test_memory PRIVATE
    test_common
    Qt6::Test
)
target_include_directories(test_memory PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests/common
)

add_test(NAME test_memory COMMAND test_memory)
