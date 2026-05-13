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
