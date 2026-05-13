CMAKE_BUILD_DIR := "build"

default: build

build:
    @mkdir -p {{ CMAKE_BUILD_DIR }}
    @cd {{ CMAKE_BUILD_DIR }} && cmake .. -DCMAKE_BUILD_TYPE=Debug 2>/dev/null && cmake --build . 2>/dev/null

test-unit: build
    @cd {{ CMAKE_BUILD_DIR }} && ctest --output-on-failure

test-e2e: build
    @./scripts/test-e2e.sh

test: test-unit test-e2e

submit-v1:
    @./scripts/submit-v1.sh

submit-v2:
    @./scripts/submit-v2.sh

clean:
    @rm -rf {{ CMAKE_BUILD_DIR }}
