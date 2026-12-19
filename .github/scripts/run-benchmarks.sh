#!/usr/bin/env bash
##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Runs every benchmark of a Release build into benchmarks-<name>.md and the job summary, and fails
## when one benchmark fails or when none exists.
##
##   .github/scripts/run-benchmarks.sh <name> <build directory>
##======================================================================================================================
set -u

name="$1"
build="$2"
out="benchmarks-$name.md"

{
  echo "# Benchmarks, $name"
  echo
  echo "Run on a shared runner with hardware counters unavailable, so cycle and"
  echo "instruction columns read zero and the rest is indicative, not a measurement."
  echo
} > "$out"

status=0
count=0
while IFS= read -r -d '' exe; do
  count=$((count + 1))
  echo "## $(basename "$exe" .exe)" >> "$out"
  "$exe" >> "$out" 2>&1 || { echo "> this one failed to run" >> "$out"; status=1; }
done < <(find "$build/benchmarks/Release" -name 'benchmarks.*.exe' -type f -print0 | sort -z)

cat "$out" >> "$GITHUB_STEP_SUMMARY"
test "$count" -gt 0 && exit $status
