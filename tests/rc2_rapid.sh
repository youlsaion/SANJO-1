#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Run after sh build.sh --host. Check each requested slot before the next turn.
set -eu
cd "$(dirname "$0")/.."
out=app/build/rc2-rapid
mkdir -p "$out"
{
    echo 'wait 3300'
    echo peakreset
    i=0
    while [ "$i" -lt 12 ]; do
        for id in 8 9 10 11 12 13 14 15 0; do
            printf 'turn PRESET 1\nwait 150\nexpect piece %s\nexpect playing 1\n' "$id"
        done
        i=$((i+1))
    done
    printf 'expect peak_db_max -0.1\npeakreset\nwait 20000\nexpect playing 1\nexpect peak_db_min -48\nexpect peak_db_max -0.1\nexpect store_writes 0\n'
} > "$out/rapid.amb"
SANJO_REFERENCE=1 app/build/host/sanjo_host "$out/rapid.amb" "$out"
