#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v035
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "79dfb97:app/dsp/$f" > "$out/reference/$f"
    done
fi
for v in v034 v035; do
    src=app/dsp
    if [ "$v" = v034 ]; then src="$out/reference"; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm
    }
    compile -DDRY_SILK tools/listen.c "$src/amb.c" -o "$out/dry"
    compile tools/listen.c "$src/amb.c" -o "$out/mix"
    for mode in Pyeongjo Gyemyeon Menari; do
        "$out/mix" "$mode" 65 > "$out/$mode-$v.pcm"
    done
    for part in jing daegeum gayageum; do
        "$out/mix" Gyemyeon 65 "$part" > "$out/$part-$v.pcm"
    done
    "$out/dry" Gyemyeon 65 > "$out/dry-$v.pcm"
done
cmp "$out/dry-v034.pcm" "$out/dry-v035.pcm"
