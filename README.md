# kepl-qd-test-2026

The directories:
- core implementation in `src/`
- GoogleTest-based tests in `tests/`
- (Optional) Test case generation in `src/gen_test_cases.cpp`
- LaTeX write-up in `docs/report.tex`

## Requirements

- CMake ≥ 3.16, C++20 compiler (GCC, Clang, or MSVC)

## Report
The final report file can be found [here](docs/report.pdf).


## Build

```bash
mkdir build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run with a given input file

Provide a path to a CSV-like file. Each line has three integers and the values are **1-based**.

```bash
./build/main path/to/input.txt
```

## Run the unit tests

```bash
./build/test_solver
```

## Clean up the build

```bash
rm -r build
```


## Optional: generate a random input file

```bash
./build/gen_test_cases           # writes tests/test_case.txt
./build/gen_test_cases --heavy   # favors fewer distinct symbols in the hidden sequence
```

## Optional: compile the write-up

```bash
cd docs
pdflatex report.tex
```
