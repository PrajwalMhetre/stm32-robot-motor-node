cmake_minimum_required(VERSION 3.20)
project(p1_unit_tests C)
enable_testing()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(test_ring_buffer
    test_ring_buffer.c
    ../../firmware/drivers/ring_buffer.c
)
target_include_directories(test_ring_buffer PRIVATE ../../firmware/drivers)
add_test(NAME ring_buffer COMMAND test_ring_buffer)
