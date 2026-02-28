#!/usr/bin/env bash
set -euo pipefail

ScriptDir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RepoRoot="$(cd "${ScriptDir}/../.." && pwd)"
FixtureRoot="${ScriptDir}"

set +e
Output="$("${RepoRoot}/scripts/check_naming.sh" \
  "${FixtureRoot}" \
  --ast \
  --ast-only \
  --compile-commands "${FixtureRoot}/compile_commands_fixture.json" 2>&1)"
Status=$?
set -e

if [[ ${Status} -eq 0 ]]; then
  echo "expected AST checker to fail for UTF-16/UTF-32-prefixed-raw-string fixture"
  echo "${Output}"
  exit 1
fi

ExpectedPath="${FixtureRoot}/include/ZTarget.h:"
DecoyPath="${FixtureRoot}/include/AUtf16Utf32PrefixedRawStringDecoy.h:"

if ! grep -Fq "${ExpectedPath}" <<<"${Output}"; then
  echo "expected attribution to target header not found"
  echo "${Output}"
  exit 1
fi

if grep -Fq "${DecoyPath}" <<<"${Output}"; then
  echo "unexpected attribution to UTF-16/UTF-32-prefixed-raw-string decoy header"
  echo "${Output}"
  exit 1
fi

echo "AST UTF-16/UTF-32-prefixed-raw-string attribution passed."
