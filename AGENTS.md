# AGENTS.md for PrimeFrame

## Scope
Defines naming and coding rules plus build/test entrypoints for contributors working in this repo.

## Naming rules
- **Namespaces:** PascalCase for public namespaces (e.g., `PrimeFrame`).
- **Types/structs/classes/enums/aliases:** PascalCase.
- **Functions (free/member/static):** lowerCamelCase.
- **Struct/class fields:** lowerCamelCase.
- **Local/file-only helpers:** lower_snake_case is acceptable in `.cpp` files (for example in anonymous namespaces or `static` helpers).
- **Constants (`constexpr`/`static`):** PascalCase; avoid `k`-prefixes.
- **Macros:** avoid new ones; if unavoidable, use `PF_` prefix and ALL_CAPS.

## Build/test workflow
- Debug: `cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug` then `cmake --build build-debug`.
- Release: `cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release` then `cmake --build build-release`.
- Options: `-DPRIMEFRAME_BUILD_TESTS=ON/OFF`, `-DPRIMEFRAME_BUILD_EXAMPLES=ON/OFF`, `-DPRIMEFRAME_BUILD_BENCHMARKS=ON/OFF`.
- Tests: from a build dir, run `ctest --output-on-failure` or execute `./PrimeFrame_tests` directly.
- Naming checks: `./scripts/check_naming.sh`; optional AST pass: `./scripts/check_naming.sh . --ast --compile-commands build-debug/compile_commands.json`; AST-only diagnostics: `./scripts/check_naming.sh . --ast --ast-only --compile-commands build-debug/compile_commands.json`.

## Tests
- Unit tests live in `tests/unit` and use doctest macros (`TEST_CASE`, `CHECK`, `REQUIRE`).
- Keep test files focused and avoid large, catch-all suites.

## Code guidelines
- Target C++23; prefer value semantics, RAII, `std::span`, and `std::optional`/`std::expected`.
- Use `std::chrono` types for durations/timeouts.
- Keep hot paths allocation-free; reuse buffers and caches where possible.
- Avoid raw `new`; use `std::unique_ptr` or `std::shared_ptr` with clear ownership intent.
