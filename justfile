CMAKE_BUILD_DIR := "build"

default: build

build:
    @mkdir -p {{ CMAKE_BUILD_DIR }}
    @cd {{ CMAKE_BUILD_DIR }} && cmake .. -DCMAKE_BUILD_TYPE=Debug 2>/dev/null && cmake --build . 2>/dev/null

test-unit: build
    @cd {{ CMAKE_BUILD_DIR }} && ctest --output-on-failure

test-e2e: build
    #!/usr/bin/env bash
    set -euo pipefail
    passed=0
    failed=0
    total=0
    for f in testcases/cases/*.c; do
        base="$(basename "$f" .c)"
        total=$((total+1))
        if ! ./build/Compilerlab4 "$f" > "/tmp/$base.s" 2>/dev/null; then
            echo "FAIL $base (compile error)"
            failed=$((failed+1))
            continue
        fi
        if ! gcc -m32 -no-pie "/tmp/$base.s" -o "/tmp/$base" 2>/dev/null; then
            echo "FAIL $base (asm error)"
            failed=$((failed+1))
            continue
        fi
        "/tmp/$base" > "/tmp/$base.out" 2>/dev/null
        if diff -q "testcases/answers/$base.ans" "/tmp/$base.out" > /dev/null 2>&1; then
            echo "PASS $base"
            passed=$((passed+1))
        else
            echo "FAIL $base"
            echo "  expected:"; cat "testcases/answers/$base.ans"
            echo "  got:"; cat "/tmp/$base.out"
            failed=$((failed+1))
        fi
    done
    echo "$passed/$total passed, $failed failed"

test: test-unit test-e2e

clean:
    @rm -rf {{ CMAKE_BUILD_DIR }}
