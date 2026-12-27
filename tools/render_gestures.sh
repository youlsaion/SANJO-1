#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v033
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "5041203:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v032 v033; do
    src=app/dsp
    if [ "$v" = v032 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    compile tools/silk.c -o "$out/dry"
    compile tools/listen.c "$src/amb.c" -o "$out/mix"
    for mode in Pyeongjo Gyemyeon Menari; do
        "$out/dry" "$mode" > "$out/$mode-$v.f32"
        "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
        "$out/mix" "$mode" 65 gayageum > "$out/$mode-$v-solo.pcm"
    done
done
