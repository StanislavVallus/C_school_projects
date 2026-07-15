cmake_minimum_required(VERSION 3.18)

# Project configuration, sources and targets
project(hw03)
set(SOURCES "cpu.c" )
set(SOURCES_LIB ${SOURCES})
set(EXECUTABLE cpu)
set(EXECUTABLE_COMPILER compiler)

# Executable
add_executable(${EXECUTABLE} ${SOURCES} main.c)
add_executable(${EXECUTABLE_COMPILER} compiler.c)

# CUT Test files
file(GLOB TESTS_CUT_GLOB "tests-cut/*.c")

# CUT Test utility files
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
set(EXECUTABLE_TESTS cpu-tests-cut)

# CUT tests executable
add_definitions(-DCUT)
add_executable(${EXECUTABLE_TESTS} ${TEST_SOURCES})

# CLI Test Files
file(GLOB TESTS_CLI_SH "tests-cli/*.sh")
file(GLOB TESTS_CLI_DATA "tests-cli/data/*")
file(COPY ${TESTS_CLI_SH} "tests-cli/cpu-tests-cli" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${TESTS_CLI_DATA} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/data)

# For compiler
target_compile_definitions(compiler PUBLIC -D_POSIX_C_SOURCE=200809L)

# For bonus
# to enable the first bonus (cmp, jmp, ...) uncomment this line:
#target_compile_definitions(cpu PUBLIC -DBONUS_JMP)

# to enable the second bonus (call, ret) uncomment this line:
#target_compile_definitions(cpu PUBLIC -DBONUS_CALL)

# -------------------------------------------------------------------
# DO NOT EDIT LINES BELOW lest you break it

# Configure compiler warnings
if (CMAKE_C_COMPILER_ID MATCHES Clang OR ${CMAKE_C_COMPILER_ID} STREQUAL GNU)
    # using regular Clang, AppleClang or GCC
    # Strongly suggested: neable -Werror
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

