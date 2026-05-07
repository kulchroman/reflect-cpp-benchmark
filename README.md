# reflect-cpp-benchmark

A lightweight benchmark suite for reflect-cpp library with various types.

## 📋 Overview

This project provides a reproducible benchmark comparing various C++ reflection techniques. It evaluates compile-time and runtime performance.

## ✅ Features

- Supports multiple reflection libraries/techniques side by side  
- Configurable via CMake to build only selected libraries or scenarios  
- Minimal dependencies and portable across platforms  

## Build + run

### Configure

```bash
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DGENERATED_TYPE_COUNT=1000
```

### Runtime benchmark (reflect-cpp JSON write)

```bash
cmake --build build --target bench_runtime_reflect
./build/bench_runtime_reflect 200
```

### Compile-time benchmark (GCC-only)

Build time is measured by timing the build of two compile-only targets:

- `compile_baseline`: generated types + `PropertiesContainer` instantiation
- `compile_reflect`: baseline + reflect-cpp JSON serialization instantiation

```bash
cmake --build build --target compile_baseline
cmake --build build --target compile_reflect

# or run the helper:
bash cmake/bench_build_time.sh build
```
