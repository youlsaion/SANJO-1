#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v07
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h nature.h timbre.h; do
        git show "71d25f1:app/dsp/$f" > "$out/reference/$f"
    done
fi
export JANGDAN=2 YEOBAEK=55 BARAM=12 VOICES=1110
for v in v061 v07; do
    src=app/dsp
    if [ "$v" = v061 ]; then src="$out/reference"; fi
    cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
       -Ibase/include -I"$src" -DSANJO_BREATH -DSANJO_TIMBRE tools/listen.c "$src/amb.c" -lm -o "$out/mix"
    VOICES=0000 "$out/mix" Pyeongjo 65 > "$out/Sanmun-$v.pcm"
    for mode in Pyeongjo Gyemyeon Menari Yukja; do
        SANJO_TRACE=1 "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm" 2> "$out/$mode-$v.csv"
    done
done
for space in 15 85; do
    YEOBAEK=$space "$out/mix" Pyeongjo 65 > "$out/Space$space-v07.pcm"
done
