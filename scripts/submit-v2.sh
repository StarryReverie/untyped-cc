#!/usr/bin/env bash
set -euo pipefail

TMPDIR=$(mktemp -d)
trap 'rm -rf "$TMPDIR"' EXIT

cp -r src/ "$TMPDIR/src/"

cat > "$TMPDIR/CMakeLists.txt" << 'CMAKEFILE'
cmake_minimum_required(VERSION 3.16)
project(lab02)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(Compilerlab2 ${SOURCES})
target_include_directories(Compilerlab2 PRIVATE ${CMAKE_SOURCE_DIR}/src)
install(TARGETS Compilerlab2 RUNTIME DESTINATION ${CMAKE_SOURCE_DIR})
CMAKEFILE

rm -f lab02.zip
(cd "$TMPDIR" && zip -r "$OLDPWD/lab02.zip" src/ CMakeLists.txt) > /dev/null

echo "Created lab02.zip ($(du -h lab02.zip | cut -f1))"
