#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
out=build/v032
mkdir -p "$out/reference"
if [ -z "${SANJO_REF:-}" ]; then
    for f in amb.c amb.h sanmun.h; do
        git show "a348d9e:app/dsp/$f" > "$out/reference/$f"
    done
fi
# Temporary listening builds only. Restore the old pitch curve for B/C
# and the old soundboard for B. Both endpoints are unmodified sources.
python3 - <<'PY'
from pathlib import Path
import shutil
root = Path('build/v032')
old = (root/'reference/sanmun.h').read_text()
new = Path('app/dsp/sanmun.h').read_text()
def restore(src, start, end):
    return src[:src.index(start)] + old[old.index(start):old.index(end, old.index(start))] + src[src.index(end, src.index(start)):]
new = restore(new, '        float t = (float)s->age', '        s->lag_step')
new = new.replace('s->pressure = (0.85f + 0.26f * r) * velocity;', 's->pressure = (velocity > 0.8f ? 1.0f : 0.54f) * (0.915f + 0.095f * r);')
for name in ['anjok', 'silk']:
    d = root/name
    d.mkdir(exist_ok=True)
    if name == 'silk':
        new = restore(new, '            x += silk_sample', '        mixl[j]')
    for f in ['amb.c','amb.h']:
        shutil.copyfile(Path('app/dsp')/f, d/f)
    (d/'sanmun.h').write_text(new)
PY
for v in reference silk anjok sanjo; do
    src="$out/$v"
    if [ "$v" = sanjo ]; then src=app/dsp; fi
    compile() {
        cc -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DEN_HOST -Ibase/include -I"$src" "$@" -lm -o "$out/listen-$v"
    }
    compile tools/silk.c
    "$out/listen-$v" > "$out/$v.f32"
    case "$v" in reference|sanjo)
        compile tools/listen.c "$src/amb.c"
        "$out/listen-$v" Gyemyeon > "$out/$v.pcm"
        "$out/listen-$v" Gyemyeon 65 gayageum > "$out/$v-solo.pcm";;
    esac
done
