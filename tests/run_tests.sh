#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Charles Vestal
# AMB-1's tests: the instrument (tests/host/amb_test.c), the whole app in fm1-base's simulator (tests/scenarios/*.amb:
# UI, chords, rhythm, persistence, the screen reader), the browser builds, and the update path against AMB-1's package
# (./build.sh first). Screenshots and audio in app/build/scenarios/. fm1-base's own tests: base/tests/run_tests.sh.
#   tests/run_tests.sh
set -u
cd "$(dirname "$0")/.."
CC="${CC:-cc}"
PY="${PYTHON:-python3}"
export AC79_SDK="${AC79_SDK:-$HOME/fw-AC79_AIoT_SDK}"   # the package's SDK files, as ./build.sh
B=app/build
OUT=$B/tests
FAIL=0
mkdir -p "$OUT" $B/scenarios
run() {
    name="$1"; shift
    if "$@" > "$OUT/$name.log" 2>&1; then
        echo "  ok   $name"
    else
        echo "  FAIL $name (see $OUT/$name.log)"
        tail -15 "$OUT/$name.log" | sed 's/^/       /'
        FAIL=1
    fi
}
run amb sh -c "$CC -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Iapp/dsp -Ibase/include \
    -o $OUT/amb_test tests/host/amb_test.c -lm && $OUT/amb_test"
run sanjo sh -c "$CC -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Iapp/dsp -Ibase/include \
    -o $OUT/sanjo_test tests/host/sanjo_test.c -lm && $OUT/sanjo_test"
run bridge sh -c "$CC -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Werror -DEN_HOST -Iapp/dsp -Ibase/include \
    -o $OUT/bridge tests/host/bridge_bench.c -lm && $OUT/bridge"
run takes sh -c "$CC -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Iapp/dsp -Ibase/include \
    -o $OUT/take_test tests/host/take_test.c -lm && $OUT/take_test"
PKG="${SANJO_PACKAGE:-$B/sanjo.fwsc}"
if [ -f "$PKG" ]; then
    run title-screen "$PY" tools/title_build.py --test-screen "$OUT"
    run ota-entry sh -c "$CC -w -o $OUT/ota_test base/tests/ota_test.c && $OUT/ota_test $PKG"
    run update-loader sh -c "head -c 100000 $B/sanjo.bin > $OUT/old_app.bin && \
        $PY base/tools/fm1pkg_make.py $OUT/old_app.bin $B/loader/ota.bin $OUT/old.fwsc >/dev/null && \
        $CC -w -o $OUT/ldr_test base/tests/ldr_test.c && $OUT/ldr_test $OUT/old.fwsc $PKG"
    if [ -f "$OUT/old.fwsc" ]; then
        run loader-retry "$PY" tests/loader_retry.py "$OUT/old.fwsc" "$PKG"
        # The original loader fixture only compares through 0x93000.
        # Exercise the complete expanded slot and preserve all data above it.
        END=$(awk '/^app_end = / {print $3}' app/fm1.toml)
        run slot-up sh -c "$CC -w -DFL_APP_END=${END}u -DLDR_SLOT_SWITCH=1 -o $OUT/up base/tests/ldr_slot_test.c && $OUT/up $OUT/old.fwsc $PKG 0x93000"
        run slot-down sh -c "$CC -w -DLDR_SLOT_SWITCH=1 -o $OUT/down base/tests/ldr_slot_test.c && $OUT/down $PKG $OUT/old.fwsc $END"
    fi
else
    echo "  skip update path (no $PKG: ./build.sh)"
fi
run host-build sh build.sh --host
if command -v emcc >/dev/null 2>&1; then
    run emu sh -c "sh build.sh --web && node tests/host/emu_test.mjs $B/emu/app.wasm"
    run pages node tests/host/pages_test.mjs $B/emu/app.wasm
    run app sh -c "sh web/app/build.sh >/dev/null && node tests/host/app_test.mjs $B/app/amb.wasm"
else
    echo "  skip emu, app (no emcc)"
fi
for s in tests/scenarios/*.amb; do
    n=$(basename "$s" .amb)
    mkdir -p "$B/scenarios/$n"
    # These two timelines inspect specific instruments at fixed times.
    if [ "$n" = landscape ] || [ "$n" = first ]; then
        run "scenario-$n" env SANJO_REFERENCE=1 $B/host/sanjo_host "$s" "$B/scenarios/$n"
    elif [ "$n" = autotour ]; then
        run "scenario-$n" $B/host/sanjo_host "$s" "$B/scenarios/$n"
    else
        # Fixtures address slots relative to the saved starting piece.
        run "scenario-$n" env SANJO_KEEP_START=1 $B/host/sanjo_host "$s" "$B/scenarios/$n"
    fi
done
run boot-logo sh -c 'cd "$1" && test -s logo.png && ! cmp -s logo.png title.png &&
    cmp title.png ../cover/Boot.png' sh "$B/scenarios/boot"
run cover-logo sh -c 'cd "$1" && test -s Boot.png && test -s Cover.png &&
    ! cmp -s Boot.png Cover.png && cmp Cover.png Held.png' sh "$B/scenarios/cover"
[ $FAIL -eq 0 ] && echo "all tests passed" || echo "TESTS FAILED"
exit $FAIL
