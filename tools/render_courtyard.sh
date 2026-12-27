#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v051
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h nature.h; do
        git show "92d8a77:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v05 v051; do
    src=app/dsp
    if [ "$v" = v05 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    flag=
    if [ "$v" = v051 ]; then flag=-DSANJO_MIXER; fi
    compile -DSANJO_NATURE $flag -DSANJO_BREATH tools/listen.c "$src/amb.c" -o "$out/mix"
    for mode in Pyeongjo Gyemyeon Menari; do
        JANGDAN=1 "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
    JANGDAN=1 BARAM=0 "$out/mix" Pyeongjo 65 > "$out/off-$v.pcm"
    for mask in 1 2 4 7; do
        SOLO=$mask JANGDAN=1 BARAM=38 "$out/mix" Pyeongjo 65 > "$out/solo-$mask-$v.pcm"
    done
done
cmp "$out/off-v05.pcm" "$out/off-v051.pcm"
SOLO=0 JANGDAN=1 BARAM=38 "$out/mix" Pyeongjo 65 > "$out/muted.pcm"
