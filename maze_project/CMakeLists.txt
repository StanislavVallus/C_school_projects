cmake_minimum_required(VERSION 3.18)

project(hw04)

# Find source files, configure target
# If you add a new source to your project, just run ‹cmake -B build -S .›
# or rerun CMake configuration from your IDE.
file(GLOB SOURCES "./*.c")
set(SOURCES_LIB ${SOURCES})
list(FILTER SOURCES_LIB EXCLUDE REGEX "/?main\\.c$")
set(EXECUTABLE maze)

# Executable
add_executable(${EXECUTABLE} ${SOURCES}
        maze.c
        check_maze.c
        solve_maze.c
        solve_maze.h
        check_maze.h)

# CUT test files
file(GLOB TESTS_CUT_GLOB "tests-cut/*.c")

# CUT test utility files
file(GLOB TESTS_CUT_LIBS_GLOB "tests-cut/libs/*.c")

foreach (file_path ${TESTS_GLOB})
    message("Found test: " ${file_path})
endforeach ()
set(TEST_SOURCES
    ${TESTS_CUT_LIBS_GLOB}
    ${TESTS_CUT_GLOB}
    ${SOURCES_LIB}
)

# CUT test target
set(EXECUTABLE_CUT_TESTS maze-tests-cut)

# CUT test executable
add_executable(${EXECUTABLE_CUT_TESTS} ${TEST_SOURCES})


# CLI Test Files
file(GLOB TESTS_CLI_SH "tests-cli/*.sh")
file(GLOB TESTS_CLI_DATA "tests-cli/data/*")
file(COPY ${TESTS_CLI_SH} "tests-cli/maze-tests-cli" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${TESTS_CLI_DATA} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/data)


# Configure compiler warnings
if (CMAKE_C_COMPILER_ID MATCHES Clang OR ${CMAKE_C_COMPILER_ID} STREQUAL GNU)
    # using regular Clang, AppleClang or GCC
    # Strongly suggested: enable -Werror
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c99 -Wall -Wextra -pedantic")
elseif (${CMAKE_C_COMPILER_ID} STREQUAL MSVC)
    # using Visual Studio C++
    target_compile_definitions(${EXECUTABLE} PRIVATE _CRT_SECURE_NO_DEPRECATE)
    target_compile_definitions(${EXECUTABLE_TESTS} PRIVATE _CRT_SECURE_NO_DEPRECATE)
    set(CMAKE_CXX_FLAGS "/permissive- /W4 /EHsc")
endif ()

if (MINGW)
    target_compile_definitions(${EXECUTABLE} PRIVATE __USE_MINGW_ANSI_STDIO=1)
    target_compile_definitions(${EXECUTABLE_TESTS} PRIVATE _CRT_SECURE_NO_DEPRECATE)
endif ()
