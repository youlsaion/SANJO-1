#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v082
mkdir -p "$out"
cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST \
    -Ibase/include -Iapp/dsp tools/listen.c app/dsp/amb.c -lm -o "$out/mix"
export SANJO_TRACE=1
SANJO_PIECE=14 "$out/mix" Menari > "$out/Bamboo.pcm" 2> "$out/Bamboo.csv"
SANJO_PIECE=0 "$out/mix" Pyeongjo > "$out/Sanmun.pcm" 2> "$out/Sanmun.csv"
