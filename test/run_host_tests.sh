#!/usr/bin/env bash
set -euo pipefail

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$(mktemp -d "${TMPDIR:-$TEST_DIR}/geq-host-tests.XXXXXX")"
trap 'rm -rf "$BUILD_DIR"' EXIT

CXX="${CXX:-g++}"
EXE_SUFFIX=""
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) EXE_SUFFIX=".exe" ;;
esac

cd "$TEST_DIR"
FLAGS=(-std=c++17 -Wall -Wextra -Werror -Istubs)

"$CXX" "${FLAGS[@]}" -o "$BUILD_DIR/test_logic$EXE_SUFFIX" test_logic.cpp
"$BUILD_DIR/test_logic$EXE_SUFFIX"

"$CXX" "${FLAGS[@]}" -o "$BUILD_DIR/test_firmware$EXE_SUFFIX" test_firmware.cpp
"$BUILD_DIR/test_firmware$EXE_SUFFIX"

"$CXX" "${FLAGS[@]}" -o "$BUILD_DIR/simulate$EXE_SUFFIX" simulate.cpp
"$BUILD_DIR/simulate$EXE_SUFFIX" 255 128 0 0 0 0 0
if ! "$BUILD_DIR/simulate$EXE_SUFFIX" --help >"$BUILD_DIR/help.txt" 2>/dev/null; then
  printf 'simulator --help failed\n' >&2
  exit 1
fi
grep -q '^Usage:' "$BUILD_DIR/help.txt"

set +e
"$BUILD_DIR/simulate$EXE_SUFFIX" 256 0 0 0 0 0 0 >/dev/null 2>&1
status=$?
set -e
if [[ $status -ne 2 ]]; then
  printf 'invalid simulator input returned %d; expected exit code 2\n' "$status" >&2
  exit 1
fi
printf 'host tests and simulator checks passed\n'
