#!/usr/bin/env bash
set -euo pipefail

TMPDIR=$(mktemp -d)
trap 'rm -rf "$TMPDIR"' EXIT

cp -r src/ "$TMPDIR/src/"

cat > "$TMPDIR/CMakeLists.txt" << 'CMAKEFILE'
cmake_minimum_required(VERSION 3.16)
project(lab01)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(Compilerlab1 ${SOURCES})
target_include_directories(Compilerlab1 PRIVATE ${CMAKE_SOURCE_DIR}/src)
CMAKEFILE

rm -f lab01.zip
(cd "$TMPDIR" && zip -r "$OLDPWD/lab01.zip" src/ CMakeLists.txt) > /dev/null

echo "Created lab01.zip ($(du -h lab01.zip | cut -f1))"
