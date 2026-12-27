#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# From the checkout root, then run python3 tools/sigimsae.py
set -eu
out=${1:-build/v02}
ref=${2:-"$out/reference"}
mkdir -p "$out" "$ref"
if [ "$#" -lt 2 ]; then
    for file in amb.c amb.h; do
        git show "v0.1.0:app/dsp/$file" > "$ref/$file"
    done
fi
compile() {
    "${CC:-cc}" -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Werror -DEN_HOST -Ibase/include "$@" -lm
}
compile -I"$ref" tools/listen.c "$ref/amb.c" -o "$out/v01"
compile -Iapp/dsp tools/listen.c app/dsp/amb.c -o "$out/v02"
compile -Iapp/dsp tools/solo.c -o "$out/solo"
for mode in Pyeongjo Gyemyeon Menari; do
    "$out/v01" "$mode" > "$out/$mode-01.pcm"
    "$out/v02" "$mode" 0 rhodes > "$out/bypass.pcm"
    cmp "$out/$mode-01.pcm" "$out/bypass.pcm"
    "$out/v02" "$mode" 65 rhodes > "$out/$mode-02.pcm"
done
for depth in 0 50 100; do
    "$out/solo" "$depth" > "$out/solo-$depth.pcm"
done
