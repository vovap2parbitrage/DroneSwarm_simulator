build:
  cmake -S . -B build
  cmake --build build -j

run: build
  ./build/simulator

test: build
  ctest --test-dir build --output-on-failure

clean:
  rm -rf build

.PHONY: build run test clean