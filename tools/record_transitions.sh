#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# 호스트 빌드 후 실행. 녹음에 약 1 GB가 필요합니다.
# Run after the host build. Allow about 1 GB for the WAVs.
set -eu
cd "$(dirname "$0")/.."
out=app/build/transitions
mkdir -p "$out"
{
    printf '%s\n' 'wait 3300' listen 'wav manual.wav'
    for action in 'tap OCT+' 'tap OCT-' 'turn PRESET 1' 'take'; do
        i=0
        while [ "$i" -lt 9 ]; do
            echo 'wait 4400'
            if [ "$action" = take ]; then
                printf '%s\n' 'press SEL' 'tap EDIT' 'release SEL' 'wait 4400' 'tap OCT+'
            else
                echo "$action"
            fi
            i=$((i+1))
        done
    done
    printf '%s\n' 'wait 4400' wavstop 'expect piece 0' 'press SEL' 'tap PLAY' 'release SEL' 'wav auto.wav'
    i=0
    while [ "$i" -lt 60 ]; do
        printf '%s\n' 'wait 60000' 'expect tour 1' 'expect playing 1' where
        i=$((i+1))
    done
    printf '%s\n' wavstop 'expect store_writes 0'
} > "$out/sequence.amb"
printf '%s\n' 'wait 3300' 'expect piece 0' 'wav Sanmun.wav' 'wait 1860000' wavstop \
    'expect piece 0' 'expect playing 1' 'expect store_writes 0' > "$out/long.amb"
for script in sequence long; do
    app/build/host/sanjo_host "$out/$script.amb" "$out" > "$out/$script.log" 2>&1
done
