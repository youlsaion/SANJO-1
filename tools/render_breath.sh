#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v04
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "64f1a1d:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v035 v04; do
    src=app/dsp
    if [ "$v" = v035 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    if [ "$v" = v04 ]; then
        compile -DSANJO_BREATH tools/listen.c "$src/amb.c" -o "$out/mix"
    else
        compile tools/listen.c "$src/amb.c" -o "$out/mix"
    fi
    for mode in Pyeongjo Gyemyeon Menari; do
        "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
done
for y in 0 100; do
    YEOBAEK=$y "$out/mix" Gyemyeon 65 > "$out/space-$y.pcm"
done
for j in 0 1 2 3; do
    YEOBAEK=15 JANGDAN=$j "$out/mix" Gyemyeon 65 > "$out/rhythm-$j.pcm"
done
for b in 0 85; do
    BARAM=$b "$out/mix" Gyemyeon 65 > "$out/air-$b.pcm"
done
