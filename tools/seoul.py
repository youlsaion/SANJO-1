"""Create same-seed preset previews from tools/listen.c host renders."""
from pathlib import Path
import wave
import numpy as np
from gestures import read
from listen import RATE, export
from nature import clip

OUT = Path("build/v08")


def preview():
    clips = []
    for name in ("Sanmun", "Seoul"):
        x = read(name, OUT)
        notes = np.loadtxt(OUT / (name + ".csv"), delimiter=",")
        print(name, len(notes), "attacks", np.unique(notes[:, 1], return_counts=True))
        assert np.isfinite(x).all() and np.max(abs(x)) < 1
        export(OUT, name, clip(x, 0, 90))
        clips.append(clip(x, 0, 30))
    export(OUT, "Sanmun_Seoul_AB", np.concatenate(clips))
    for name, duration in (("Sanmun", 90), ("Seoul", 90), ("Sanmun_Seoul_AB", 60)):
        with wave.open(str(OUT / (name + ".wav"))) as w:
            assert w.getparams()[:4] == (2, 2, RATE, duration * RATE)


if __name__ == "__main__":
    preview()
