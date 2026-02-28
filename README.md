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

Run naming policy checks:

```sh
./scripts/check_naming.sh
```

Run optional compile-commands-aware AST naming checks:

```sh
./scripts/check_naming.sh . --ast --compile-commands build-debug/compile_commands.json
```

Run AST-only diagnostics (skip parser checks):

```sh
./scripts/check_naming.sh . --ast --ast-only --compile-commands build-debug/compile_commands.json
```

## Docs
- `docs/ui-render-plan.md`

## API Overview

Primary public headers:
- `PrimeFrame/Frame.h`: tree, primitive, callback, and theme authoring APIs.
- `PrimeFrame/Layout.h`: `LayoutEngine` and `LayoutOutput`.
- `PrimeFrame/Flatten.h`: flattening into `RenderBatch`.
- `PrimeFrame/Events.h` and `PrimeFrame/Focus.h`: input routing and focus handling.
- `PrimeFrame/PrimeManifestAdapter.h`: conversion from PrimeFrame batches to PrimeManifest batches.

Typical frame flow:
1. Build/update a `PrimeFrame::Frame`.
2. Run `PrimeFrame::LayoutEngine::layout`.
3. Run `PrimeFrame::flattenToRenderBatch`.
4. Optionally convert with `appendPrimeFrameRenderBatchToPrimeManifest`.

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
