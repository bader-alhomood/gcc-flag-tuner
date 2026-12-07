#!/usr/bin/env bash
# Times selected PolyBench kernels at -O0, -O1, -O2 and -O3.
# Output: results/baselines/baselines.csv (benchmark,dataset,level,run,seconds)
#
# Usage:  ./scripts/run_baselines.sh            (5 runs per level)
#         REPEATS=10 ./scripts/run_baselines.sh (10 runs per level)
set -euo pipefail

PB=benchmarks/polybench
OUT=results/baselines
BIN=work/baselines
REPEATS=${REPEATS:-5}

# Each entry: <folder inside PolyBench> <dataset size>
BENCHMARKS=(
  "linear-algebra/blas/gemm LARGE"
  "linear-algebra/solvers/cholesky LARGE"
  "linear-algebra/kernels/doitgen LARGE"
  "stencils/jacobi-2d LARGE"
  "stencils/seidel-2d MEDIUM"
  "stencils/heat-3d MEDIUM"
  "stencils/adi MEDIUM"
  "datamining/correlation LARGE"
  "medley/floyd-warshall MEDIUM"
  "medley/deriche LARGE"
)
LEVELS=(O0 O1 O2 O3)

mkdir -p "$OUT" "$BIN"
CSV="$OUT/baselines.csv"
echo "benchmark,dataset,level,run,seconds" > "$CSV"
gcc --version | head -1 > "$OUT/gcc_version.txt"

for entry in "${BENCHMARKS[@]}"; do
  read -r dir size <<< "$entry"
  name=$(basename "$dir")

  for level in "${LEVELS[@]}"; do
    exe="$BIN/${name}_${level}"
    gcc "-$level" -I "$PB/utilities" -I "$PB/$dir" \
        "$PB/utilities/polybench.c" "$PB/$dir/$name.c" \
        -DPOLYBENCH_TIME "-D${size}_DATASET" -lm -o "$exe"

    for run in $(seq 1 "$REPEATS"); do
      seconds=$("$exe")
      echo "$name,$size,$level,$run,$seconds" >> "$CSV"
      echo "  $name -$level  run $run: ${seconds}s"
    done
  done
done

echo "Saved $CSV"