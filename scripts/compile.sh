#!/usr/bin/env bash
set -euo pipefail

skip_tests=0
if [[ "${1:-}" == "--skip-tests" ]]; then
  skip_tests=1
  shift
fi

if [[ $# -ne 0 ]]; then
  echo "Usage: $0 [--skip-tests]" >&2
  exit 1
fi

cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug

if [[ $skip_tests -eq 0 ]]; then
  (
    cd build-debug
    ctest --output-on-failure
  )
fi
