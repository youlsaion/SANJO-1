#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Compare the same sequence, including isolated parts, in two independent engines.
set -eu
out=${1:-build/v031}
ref=${2:-"$out/reference"}
mkdir -p "$out" "$ref"
if [ "$#" -lt 2 ]; then
    for file in amb.c amb.h sanmun.h; do
        git show "aff43e6:app/dsp/$file" > "$ref/$file"
    done
fi
render() {
    src=$1
    exe="$out/$2"
    "${CC:-cc}" -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
        -Ibase/include -I"$src" tools/listen.c "$src/amb.c" -lm -o "$exe"
    for mode in Gyemyeon Pyeongjo Menari; do
        "$exe" "$mode" > "$out/$mode-$2.pcm"
    done
    for part in jing daegeum gayageum; do
        "$exe" Gyemyeon 65 "$part" > "$out/$part-$2.pcm"
    done
}
render app/dsp v031
render "$ref" v03
