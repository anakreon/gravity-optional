#!/usr/bin/env bash
set -euo pipefail

BIN="./gravity-optional"
ACTUAL="$(mktemp)"
trap 'rm -f "$ACTUAL"' EXIT

if [ ! -x "$BIN" ]; then
  make
fi

failures=0

for input_file in tests/e2e/*_input.txt; do
  case_name="$(basename "$input_file" _input.txt)"
  expected_file="tests/e2e/${case_name}_expected.txt"

  if [ ! -f "$expected_file" ]; then
    echo "[FAIL] $case_name: missing $expected_file"
    failures=$((failures + 1))
    continue
  fi

  "$BIN" < "$input_file" > "$ACTUAL"

  if diff -u "$expected_file" "$ACTUAL"; then
    echo "[OK] $case_name"
  else
    echo "[FAIL] $case_name: output differs from expected"
    failures=$((failures + 1))
  fi
done

if [ "$failures" -eq 0 ]; then
  echo "[OK] All E2E tests passed"
  exit 0
else
  echo "[SUMMARY] Failed E2E tests: $failures"
  exit 1
fi
