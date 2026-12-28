#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v089
mkdir -p "$out"
cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
   -Ibase/include -Iapp/dsp tools/listen.c app/dsp/amb.c -lm -o "$out/mix"
render() {
    SANJO_TRACE=1 SANJO_PIECE=$1 "$out/mix" "$3" > "$out/$2.pcm" 2> "$out/$2.csv"
}
render 13 Moon Gyemyeon
render 12 Rain Gyemyeon
render 11 Palace Pyeongjo
render 10 Sea Gyemyeon
render 9 Snow Pyeongjo
render 8 River Menari
render 14 Bamboo Menari
render 15 Seoul Pyeongjo
render 0 Sanmun Pyeongjo
