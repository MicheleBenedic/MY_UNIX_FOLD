cmake_minimum_required(VERSION 3.25)

project(MY_UNIX_FOLD LANGUAGES C)

# C23 in ISO mode, without GNU extensions.
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Treat compiler warnings as errors.
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)

if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wformat=2)
endif()

# Use only the configuration flags specified below.
foreach(config IN ITEMS DEBUG RELWITHDEBINFO RELEASE)
    set(CMAKE_C_FLAGS_${config} "")
endforeach()

# Debug: symbols and runtime checks for memory errors and undefined behavior.
add_compile_options(
    "$<$<CONFIG:Debug>:-O0>"
    "$<$<CONFIG:Debug>:-g3>"
    "$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"
    "$<$<CONFIG:Debug>:-fsanitize=address,undefined>"
    "$<$<CONFIG:Debug>:-fno-sanitize-recover=undefined>"
    "$<$<CONFIG:RelWithDebInfo>:-O3>"
    "$<$<CONFIG:RelWithDebInfo>:-march=native>"
    "$<$<CONFIG:RelWithDebInfo>:-g>"
    "$<$<CONFIG:RelWithDebInfo>:-fno-omit-frame-pointer>"
    "$<$<CONFIG:Release>:-O3>"
    "$<$<CONFIG:Release>:-march=native>"
)
add_link_options(
    "$<$<CONFIG:Debug>:-fsanitize=address,undefined>"
    "$<$<CONFIG:Debug>:-fno-sanitize-recover=undefined>"
)
add_compile_definitions("$<$<CONFIG:RelWithDebInfo,Release>:NDEBUG>")


include(CTest)
include(FetchContent)

FetchContent_Declare(
    cmocka
    GIT_REPOSITORY https://gitlab.com/cmocka/cmocka.git
    GIT_TAG        cmocka-2.0.0
    GIT_SHALLOW    1
)
    
# Configure CMocka options before making available
set(WITH_STATIC_LIB ON CACHE BOOL "Build static library" FORCE)
set(WITH_EXAMPLES OFF CACHE BOOL "Build examples" FORCE)
set(UNIT_TESTING ON CACHE BOOL "Build unit tests" FORCE)

FetchContent_MakeAvailable(cmocka)

add_executable(MY_UNIX_FOLD
    src/main.c
    src/fold.c
)

target_include_directories(MY_UNIX_FOLD PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(MY_UNIX_FOLD_TESTS
    tests/test_main.c
)

target_link_libraries(MY_UNIX_FOLD_TESTS PRIVATE cmocka-static)

target_compile_definitions(MY_UNIX_FOLD PRIVATE _POSIX_C_SOURCE=200809L)
target_compile_definitions(MY_UNIX_FOLD_TESTS PRIVATE _POSIX_C_SOURCE=200809L)

add_test(NAME MyTestSuite COMMAND MY_UNIX_FOLD_TESTS)
