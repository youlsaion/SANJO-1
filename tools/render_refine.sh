#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v061
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h nature.h timbre.h; do
        git show "582ad12:app/dsp/$f" > "$out/reference/$f"
    done
fi
export JANGDAN=2
for v in v06 v061; do
    src=app/dsp
    if [ "$v" = v06 ]; then src="$out/reference"; fi
    cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
       -Ibase/include -I"$src" -DSANJO_BREATH -DSANJO_TIMBRE tools/listen.c "$src/amb.c" -lm -o "$out/mix"
    "$out/mix" Pyeongjo 65 > "$out/original-$v.pcm"
    for mode in Pyeongjo Gyemyeon Menari Yukja; do
        VOICES=1111 "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
    for part in daegeum gayageum bass jing; do
        BARAM=0 VOICES=1111 "$out/mix" Pyeongjo 65 "$part" > "$out/$part-$v.pcm"
    done
    BARAM=0 VOICES=1112 "$out/mix" Pyeongjo 65 jing > "$out/stone-$v.pcm"
done
cmp "$out/original-v06.pcm" "$out/original-v061.pcm"
