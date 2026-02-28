#!/usr/bin/env bash
set -euo pipefail

ScriptDir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ $# -eq 0 ]]; then
  exec python3 "${ScriptDir}/check_naming.py" "$(pwd)"
fi

exec python3 "${ScriptDir}/check_naming.py" "$@"
