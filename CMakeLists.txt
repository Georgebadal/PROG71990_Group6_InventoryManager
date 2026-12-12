cmake_minimum_required(VERSION 3.10)
project(inventory C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Main program
add_executable(inventory main.c functions.c functions.h)

# Unit tests (reuse functions.c, no main.c)
add_executable(inventory_tests tests.c functions.c functions.h)
target_link_libraries(inventory_tests m)

enable_testing()
add_test(NAME inventory_tests COMMAND inventory_tests)