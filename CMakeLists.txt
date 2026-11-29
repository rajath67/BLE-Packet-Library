cmake_minimum_required(VERSION 3.20)

project(BLE_Packet_Library LANGUAGES C CXX)

if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(--coverage)
    add_link_options(--coverage)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/googletest)

add_library(ble_parser
    src/ble_parser.c
    src/ble_packet.c
    src/ble_att.c
)

target_include_directories(ble_parser PUBLIC include)

add_executable(ble_parser_tests tests/test_ble_parser.cpp)

target_link_libraries(ble_parser_tests
    PRIVATE
    ble_parser
    GTest::gtest_main
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(ble_parser_tests)