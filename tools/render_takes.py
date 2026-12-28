"""Render the current listening set on Linux. Run at the repository root."""
import csv
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile
import wave

import numpy as np

PIECES = [(0, "Sanmun", "Pyeongjo"), (8, "River", "Menari"),
          (9, "Snow", "Pyeongjo"), (10, "Sea", "Gyemyeon"),
          (11, "Palace", "Pyeongjo"), (12, "Rain", "Gyemyeon"),
          (13, "Moon", "Gyemyeon"), (14, "Bamboo", "Menari"),
          (15, "Seoul", "Pyeongjo")]
RATE = 44100


def render(exe, slot, mode, seed, seconds=90):
    env = {k: v for k, v in os.environ.items() if not k.startswith("SANJO_")}
    env.update(SANJO_PIECE=str(slot), SANJO_TRACE="1", SANJO_SEED=str(seed),
               SANJO_SECONDS=str(seconds))
    data = subprocess.run([exe, mode], env=env, check=True, capture_output=True)
    samples = np.frombuffer(data.stdout, "<i4").reshape(seconds * RATE, 2)
    if samples.min() <= -8388608 or samples.max() >= 8388608 or samples.std() < 3000:
        raise ValueError((slot, seed, "check output level"))
    return samples.astype(np.float32) / 8388608


def save(path, samples):
    audio = samples.copy()
    audio[:441] *= np.linspace(0, 1, 441)[:, None]
    audio[-22050:] *= np.linspace(1, 0, 22050)[:, None]
    with wave.open(str(path), "wb") as w:
        w.setparams((2, 2, RATE, 0, "NONE", "NONE"))
        w.writeframes(np.rint(audio * 32767).astype("<i2").tobytes())


def main():
    out = Path("build/takes")
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as temp, (out / "levels.csv").open("w", newline="") as f:
        exe = str(Path(temp) / "listen")
        subprocess.run([os.getenv("CC", "cc"), "-O2", "-ffp-contract=off", "-std=c99",
                        "-DEN_HOST", "-Ibase/include", "-Iapp/dsp", "tools/listen.c",
                        "app/dsp/amb.c", "-lm", "-o", exe], check=True)
        report = csv.writer(f)
        report.writerow(["piece", "take", "seed", "peak_dBFS", "rms_dBFS", "sha256_f32"])
        for slot, name, mode in PIECES:
            seeds = [101, 2849, 17912] if slot else [101, 17912, 55244, 2849, 41879]
            seen = set()
            for j, seed in enumerate(seeds, 1):
                samples = render(exe, slot, mode, seed)
                digest = hashlib.sha256(samples.tobytes()).hexdigest()
                if digest in seen:
                    raise ValueError((name, seed, "duplicate take"))
                seen.add(digest)
                save(out / f"{name}_Take{j:02}.wav", samples)
                report.writerow([name, j, seed, 20*np.log10(abs(samples).max()),
                                 20*np.log10(samples.std()), digest])
            print(name, len(seen))


if __name__ == "__main__":
    main()
