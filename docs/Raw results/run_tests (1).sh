#!/bin/bash
set -euo pipefail

EXEC=./dict2
DATASETS=("15" "100" "1000" "10000" "1000_dupekeys" "1000_randomkeys")
STRUCTS=("1" "2")
OUTDIR="results"
PERL_SCRIPT="analyse.pl"

mkdir -p "$OUTDIR"

TIME_CMD="/usr/bin/time -v"

for ds in "${DATASETS[@]}"; do
    for st in "${STRUCTS[@]}"; do
        NAME="ds${ds}_struct${st}"
        DATA="tests/dataset_${ds}.csv"
        INFILE="tests/test${ds}.in"

        echo "=== Dataset $ds | Struct $st ==="

        # --- 1. Runtime + Memory ---
        echo "[TIME+MEM]" > "$OUTDIR/${NAME}.time.txt"
        { $TIME_CMD $EXEC "$st" "$DATA" "$OUTDIR/${NAME}.out" \
            < "$INFILE" > "$OUTDIR/${NAME}.stdout.out"; } \
            2>> "$OUTDIR/${NAME}.time.txt"

        # --- 2. Comparisons (Perl script) ---
        perl "$PERL_SCRIPT" "$OUTDIR/${NAME}.stdout.out" > "$OUTDIR/${NAME}.cmp.txt"
    done
done
