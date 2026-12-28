#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Run after sh build.sh --host. Inspect peaks per minute, including transitions.
set -eu
out=app/build/tour-soak
mkdir -p "$out"
{
    printf '%s\n' 'wait 3200' listen 'press SEL' 'tap PLAY' 'release SEL'
    i=0
    while [ "$i" -lt 60 ]; do
        printf '%s\n' peakreset 'wait 60000' 'expect tour 1' 'expect playing 1' 'expect dirty 0' \
          'expect peak_db_min -48' 'expect peak_db_max 0' where
        i=$((i+1))
    done
    echo 'expect store_writes 0'
} > "$out/hour.amb"
app/build/host/sanjo_host "$out/hour.amb" "$out"
