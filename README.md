# PrimeFrame

PrimeFrame is a C++23 UI layout and rect hierarchy system that builds render batches for PrimeManifest.

## Building

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

```sh
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

Optional configuration:
- `-DPRIMEFRAME_BUILD_TESTS=ON/OFF` toggles tests.
- `-DPRIMEFRAME_BUILD_EXAMPLES=ON/OFF` toggles example binaries.
- `-DPRIMEFRAME_BUILD_BENCHMARKS=ON/OFF` toggles benchmark binaries.

## Tests

From a build dir:

```sh
ctest --output-on-failure
```

Or run the test binary directly:

```sh
./PrimeFrame_tests
```

## Docs
- `docs/ui-render-plan.md`

## Benchmarks

Run the benchmark binary from a build directory:

```sh
./primeframe_bench
```

Optional flags:
- `--warmup N`
- `--frames N`
- `--static N`
- `--medium N`
- `--stress N`
