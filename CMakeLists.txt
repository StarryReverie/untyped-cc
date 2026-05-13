cmake_minimum_required(VERSION 3.16)
project(compiler-lab)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(STRICT_WARNINGS
    -pedantic
    -pedantic-errors
    -Wall
    -Wextra
    -Werror
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wold-style-cast
    -Wcast-qual
    -Wcast-align
    -Wstrict-overflow=5
    -Wmissing-include-dirs
    -Wundef
    -Winit-self
    -Wdouble-promotion
    -Wlogical-op
    -Wduplicated-cond
    -Wnull-dereference
    -Wformat=2
    -Wmissing-declarations
    -Wredundant-decls
    -Woverloaded-virtual
    -Wnon-virtual-dtor
)

file(GLOB_RECURSE COMPILER_SOURCES "src/*.cpp")
list(FILTER COMPILER_SOURCES EXCLUDE REGEX "src/main\\.cpp$")

add_executable(Compilerlab4
    src/main.cpp
    ${COMPILER_SOURCES}
)
target_compile_options(Compilerlab4 PRIVATE ${STRICT_WARNINGS})
target_compile_features(Compilerlab4 PRIVATE cxx_std_14)
target_include_directories(Compilerlab4 PRIVATE ${CMAKE_SOURCE_DIR}/src)

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

enable_testing()

file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
add_executable(tests ${TEST_SOURCES} ${COMPILER_SOURCES})
target_compile_options(tests PRIVATE ${STRICT_WARNINGS})
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)
target_compile_features(tests PRIVATE cxx_std_14)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(tests)
