#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# One process per render, stereo signed 24-bit samples in int32 containers.
set -eu
cd "$(dirname "$0")/.."
out=${1:-build/rc2}
mkdir -p "$out"
exe=$(mktemp)
trap 'rm -f "$exe"' EXIT
cc -O2 -std=c99 -ffp-contract=off -DEN_HOST -DSANJO_NATURE -DSANJO_MIXER -Ibase/include -Iapp/dsp tools/listen.c app/dsp/amb.c -lm -o "$exe"
unset SOLO SANJO_TRACE SANJO_EVOLVE
export SANJO_SECONDS=300
for slot in 0 8 9 10 11 12 13 14 15; do
    case $slot in
        8|14) mode=Menari ;;
        10|12|13) mode=Gyemyeon ;;
        *) mode=Pyeongjo ;;
    esac
    for seed in 101 2849 air; do
        file="$out/$slot-$seed.raw"
        if [ "$seed" = air ]; then
            SOLO=7 SANJO_PIECE=$slot SANJO_SEED=101 "$exe" "$mode" > "$file.part"
        else
            SANJO_PIECE=$slot SANJO_SEED=$seed "$exe" "$mode" > "$file.part"
        fi
        mv "$file.part" "$file"
        echo "$file"
    done
done
