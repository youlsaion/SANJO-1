#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v034
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "fe950f6:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v033 v034; do
    src=app/dsp
    if [ "$v" = v033 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    compile -DDRY_SILK tools/listen.c "$src/amb.c" -o "$out/dry"
    compile tools/listen.c "$src/amb.c" -o "$out/mix"
    for mode in Pyeongjo Gyemyeon Menari; do
        "$out/dry" "$mode" 65 gayageum > "$out/$mode-$v-dry.pcm"
        "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
        "$out/mix" "$mode" 65 gayageum > "$out/$mode-$v-solo.pcm"
    done
done
for density in 10 85; do
    SILK_DENSITY=$density "$out/dry" Gyemyeon 65 gayageum > "$out/density-$density.pcm"
done
