"""Run from the checkout with Python, NumPy, Git and a C compiler on Linux."""
import argparse
from contextlib import nullcontext
import subprocess
import tempfile
import wave
from pathlib import Path

import numpy as np

RATE = 44100
TAKES = ["AMB-1_Dorian", "SANJO-1_Pyeongjo", "SANJO-1_Gyemyeon", "SANJO-1_Menari"]


def export(out, name, audio):
    raw = np.rint(audio * 32767).astype("<i2").tobytes()
    with wave.open(str(out / (name + ".wav")), "wb") as f:
        f.setparams((2, 2, RATE, 0, "NONE", "not compressed"))
        f.writeframes(raw)
    print(name, len(audio) / RATE, "s", "peak", np.max(abs(audio)),
          "RMS", np.mean(audio ** 2) ** 0.5)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw", type=Path, help="use existing .pcm renders from tools/listen.c")
    parser.add_argument("--out", type=Path, default=Path("build/audio"))
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    with (nullcontext(args.raw) if args.raw else tempfile.TemporaryDirectory()) as tmp:
        work = Path(tmp)
        if not args.raw:
            for exe, rev in [("original", "9157f76"), ("sanjo", "v0.1.0")]:
                src = work / rev
                src.mkdir()
                for name in ("amb.c", "amb.h"):
                    (src / name).write_bytes(subprocess.check_output(["git", "show", f"{rev}:app/dsp/{name}"]))
                subprocess.run(["cc", "-O2", "-ffp-contract=off", "-std=c99", "-DEN_HOST",
                                "-Ibase/include", "-I" + str(src), "tools/listen.c", src / "amb.c",
                                "-lm", "-o", work / exe], check=True)
        excerpts = []
        for i, name in enumerate(TAKES):
            mode = name.split("_")[1]
            data = ((args.raw / (mode + ".pcm")).read_bytes() if args.raw else
                    subprocess.check_output([work / ("sanjo" if i else "original"), mode]))
            x = np.frombuffer(data, dtype=np.int32).reshape(90 * RATE, 2).astype(float) / 8388608
            assert 0.01 < np.max(abs(x)) < 1
            x[-2 * RATE:] *= np.linspace(1, 0, 2 * RATE)[:, None]
            export(args.out, name, x)
            clip = x[15 * RATE:45 * RATE].copy()
            clip *= 0.09 / np.sqrt(np.mean(clip ** 2))
            ramp = np.linspace(0, 1, RATE // 4)[:, None]
            clip[:len(ramp)] *= ramp
            clip[-len(ramp):] *= ramp[::-1]
            excerpts.append(clip)
        sequence = np.concatenate(excerpts)
        sequence *= min(1, 0.92 / np.max(abs(sequence)))
        export(args.out, "SANJO-1_v0.1_comparison", sequence)


if __name__ == "__main__":
    main()
