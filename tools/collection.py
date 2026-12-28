"""Package the host DSP renders from render_collection.sh without level matching."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import wave
import numpy as np
from gestures import read
from listen import RATE, export
from nature import clip

ROOT = Path("build/v089")
PIECES = ("Sanmun", "Seoul", "Bamboo", "Moon", "Rain", "Palace", "Sea", "Snow", "River")
STEM = "SANJO-1_v0.8.9"


def verify(name, duration):
    path = ROOT / (name + ".wav")
    with wave.open(str(path)) as wav:
        assert wav.getparams()[:4] == (2, 2, RATE, duration * RATE)
        assert len(wav.readframes(duration * RATE)) == duration * RATE * 4
    return path


def main():
    excerpts = []
    paths = []
    for name in PIECES:
        x = read(name, ROOT)
        assert np.isfinite(x).all() and np.max(abs(x)) < 1
        assert np.std(x) > .005
        export(ROOT, name, clip(x, 0, 90))
        paths.append(verify(name, 90))
        # Include a complete chime/pluck exchange in Snow.
        excerpts.append(clip(x, 0, 20))
    export(ROOT, STEM + "_Preview", np.concatenate(excerpts))
    verify(STEM + "_Preview", len(PIECES) * 20)
    with ZipFile(ROOT / (STEM + "_WAV.zip"), "w", ZIP_DEFLATED, compresslevel=2) as bundle:
        for index, path in enumerate(paths, 1):
            bundle.write(path, f"{index:02d}-{path.name}")
    with ZipFile(ROOT / (STEM + "_WAV.zip")) as bundle:
        assert len(bundle.namelist()) == 9 and bundle.testzip() is None


if __name__ == "__main__":
    main()
