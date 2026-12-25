cmake_minimum_required(VERSION 3.10)
project(allocators C)

set(CMAKE_C_STANDARD 11)

add_library(allocator STATIC allocator.c best.c buddy.c)

add_executable(compare main.c)
target_link_libraries(compare allocator)

add_executable(tests tests.c)
target_link_libraries(tests allocator)

enable_testing()
add_test(NAME allocators COMMAND tests)
