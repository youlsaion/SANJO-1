#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=${1:-build/v03}
ref=${2:-"$out/reference"}
mkdir -p "$out" "$ref"
if [ "$#" -lt 2 ]; then
    for file in amb.c amb.h; do
        git show "4ff898a:app/dsp/$file" > "$ref/$file"
    done
fi
compile() {
    "${CC:-cc}" -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include "$@" -lm
}
compile -I"$ref" tools/listen.c "$ref/amb.c" -o "$out/v02"
compile -Iapp/dsp tools/listen.c app/dsp/amb.c -o "$out/v03"
for mode in Gyemyeon Pyeongjo Menari; do
    "$out/v02" "$mode" > "$out/$mode-02.pcm"
    "$out/v03" "$mode" > "$out/$mode-03.pcm"
done
for layer in jing daegeum gayageum; do
    "$out/v03" Gyemyeon 65 "$layer" > "$out/$layer.pcm"
done
