# SPDX-License-Identifier: MPL-2.0
"""Measure the files from rc2_render.sh with FFmpeg's EBU R128 filter."""
import argparse
import csv
import math
from pathlib import Path
import re
import subprocess
import time

import numpy as np

parser = argparse.ArgumentParser()
parser.add_argument('directory', type=Path)
parser.add_argument('--ffmpeg', default='ffmpeg')
parser.add_argument('--wait', action='store_true')
args = parser.parse_args()


def levels(path):
    deadline = time.monotonic() + 600
    while args.wait and not path.exists() and time.monotonic() < deadline:
        time.sleep(1)
    data = np.memmap(path, dtype='<i4', mode='r')
    if data.size != 300 * 44100 * 2 or data.max() >= 8388607 or data.min() <= -8388608:
        raise ValueError(path)
    rms = 10 * math.log10(np.mean(np.square(data, dtype=np.float64)) / 8388608**2)
    # Restore 24-bit scaling before measuring, without resampling or normalizing.
    cmd = [args.ffmpeg, '-nostats', '-hide_banner', '-f', 's32le', '-ar', '44100',
           '-ac', '2', '-i', str(path), '-af', 'volume=256,ebur128=peak=true',
           '-f', 'null', '-']
    log = subprocess.run(cmd, capture_output=True, check=True).stderr.decode(errors='replace')
    summary = log.split('Summary:')[-1]
    integrated, peak = [float(re.search(k + r':\s+(-?[\d.]+)', summary)[1]) for k in ('I', 'Peak')]
    short = [float(x) for x in re.findall(r'\bS:\s*(-?[\d.]+)', log)]
    active = [x for x in short if x >= max(-70, integrated - 10)]
    if peak >= 0 or not active:
        raise ValueError((path, integrated, peak))
    return integrated, round(float(np.median(active)), 1), peak, round(rms, 2)


with (args.directory / 'levels.csv').open('w', newline='') as out:
    writer = csv.writer(out)
    writer.writerow(['slot', 'seed', 'I_LUFS', 'active_S50_LUFS', 'dBTP', 'rms_dBFS'])
    for slot in [0, *range(8, 16)]:
        for seed in (101, 2849, 'air'):
            row = [slot, seed, *levels(args.directory / f'{slot}-{seed}.raw')]
            writer.writerow(row)
            out.flush()
            print(*row, flush=True)
