# 00 — C++ Environment and Build Fundamentals

**Status: Initial experiment set completed.**

This stage establishes the compilation and build-system foundations used by
GraphForge.

## Experiments in this directory

- `hello.cpp`: basic C++ program and compiler pipeline exploration.
- `multi_file/`: separate translation units, declarations, definitions,
  object files, symbol resolution, and linking.
- `odr_experiment/`: header inclusion, One Definition Rule (ODR), and the
  correction using a declaration in a header and one definition in a source file.
- `cmake_experiment/`: CMake executable and reusable static-library targets.

## Concepts covered

Preprocessing, assembly, object files, linking, symbol tables, undefined
references, dynamic dependencies, header guards, translation units, ODR,
CMake targets, include directories, and target dependencies.

## Build examples

Compile the simple program into an ignored build directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic hello.cpp -o build/hello
./build/hello
```

Build the CMake exercise:

```bash
cd cmake_experiment
cmake -S . -B build
cmake --build build -j"$(nproc)"
./build/cmake_experiment
```

Generated output belongs in `build/`; do not commit executables, object files,
static libraries, preprocessed output, or generated assembly.
