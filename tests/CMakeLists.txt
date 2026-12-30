# Корневой CMakeLists.txt для tests/
# Подключается из корневого CMakeLists.txt при BUILD_TEST=ON

find_package(Qt6 REQUIRED COMPONENTS Test)
set(CMAKE_AUTOMOC ON)

# Общие mock-объекты
add_library(test_common STATIC
    common/mock_memory.cpp
    common/mock_io.cpp
)
target_include_directories(test_common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common
)
target_link_libraries(test_common PUBLIC console_core)

# Подкаталоги
add_subdirectory(cpu)
add_subdirectory(memory)
