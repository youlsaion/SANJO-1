#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# One uninterrupted host process. A peak check cannot detect short dropouts.
set -eu
cd "$(dirname "$0")/.."
out=app/build/rc2-tour
mkdir -p "$out"
{
    printf 'wait 3300\npress SEL\ntap PLAY\nrelease SEL\nlisten\n'
    i=0
    while [ "$i" -lt 480 ]; do
        printf 'peakreset\nwait 60000\nexpect tour 1\nexpect playing 1\nexpect peak_db_max -0.1\nexpect peak_db_min -80\nwhere\n'
        i=$((i+1))
    done
    printf 'expect store_writes 0\n'
} > "$out/tour.amb"
SANJO_REFERENCE=1 app/build/host/sanjo_host "$out/tour.amb" "$out"
