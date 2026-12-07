#!/usr/bin/env bash
# Downloads PolyBench/C 4.2.1 into benchmarks/polybench (not committed to git).
set -euo pipefail

DEST=benchmarks/polybench

if [ -f "$DEST/utilities/polybench.c" ]; then
  echo "PolyBench already present in $DEST"
  exit 0
fi

git clone --depth 1 https://github.com/MatthiasJReisinger/PolyBenchC-4.2.1.git "$DEST"
rm -rf "$DEST/.git"
echo "PolyBench downloaded to $DEST"