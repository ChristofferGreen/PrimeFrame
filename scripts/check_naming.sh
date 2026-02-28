#!/usr/bin/env bash
set -euo pipefail

RootDir="${1:-$(pwd)}"

exec python3 "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/check_naming.py" "${RootDir}"
