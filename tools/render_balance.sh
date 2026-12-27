#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v041
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "a8c519d:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v04 v041; do
    src=app/dsp
    if [ "$v" = v04 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    compile -DSANJO_BREATH tools/listen.c "$src/amb.c" -o "$out/mix"
    for mode in Pyeongjo Gyemyeon Menari; do
        JANGDAN=1 "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
    for part in jing daegeum gayageum; do
        JANGDAN=1 BARAM=0 "$out/mix" Pyeongjo 65 "$part" > "$out/$part-$v.pcm"
    done
done
