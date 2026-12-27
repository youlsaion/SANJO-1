#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v06
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h nature.h; do
        git show "09c495b:app/dsp/$f" > "$out/reference/$f"
    done
fi
export JANGDAN=2
for v in v051 v06; do
    src=app/dsp
    flag=-DSANJO_TIMBRE
    if [ "$v" = v051 ]; then src="$out/reference"; flag=; fi
    cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
       -Ibase/include -I"$src" -DSANJO_BREATH $flag tools/listen.c "$src/amb.c" -lm -o "$out/mix"
    "$out/mix" Pyeongjo 65 > "$out/original-$v.pcm"
    for mode in Pyeongjo Gyemyeon Menari; do
        VOICES=1111 "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
    for part in daegeum gayageum bass jing; do
        BARAM=0 VOICES=1111 "$out/mix" Pyeongjo 65 "$part" > "$out/$part-$v.pcm"
    done
done
VOICES=1112 "$out/mix" Yukja 65 > "$out/Yukja.pcm"
BARAM=0 VOICES=1112 "$out/mix" Pyeongjo 65 jing > "$out/stone.pcm"
VOICES=0000 "$out/mix" Menari 65 > "$out/descending.pcm"
cmp "$out/original-v051.pcm" "$out/original-v06.pcm"
