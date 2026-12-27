"""Run after sh tools/render_courtyard.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile, ZIP_STORED
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from nature import clip

ROOT = Path("build/v051")
OUT = ROOT / "wav"


def main():
    OUT.mkdir(exist_ok=True)
    paths = []

    def save(name, x):
        assert np.isfinite(x).all() and np.max(abs(x)) < 1
        export(OUT, name, x)
        path = OUT / (name + ".wav")
        with wave.open(str(path), "rb") as f:
            assert (f.getnchannels(), f.getsampwidth(), f.getframerate(),
                    f.getnframes()) == (2, 2, RATE, len(x))
        paths.append(path)

    muted = np.fromfile(ROOT / "muted.pcm", "<i4")
    assert muted.size == 90 * RATE * 2 and not np.any(muted)
    versions = ("v05", "v051")
    for mask, name, start in [(4, "Eaves", 3), (2, "Stream", 0),
                              (1, "Leaves", 0), (7, "Courtyard", 0)]:
        pair = [read(f"solo-{mask}-{v}", ROOT) for v in versions]
        cuts = [clip(x, start, 10) for x in pair]
        assert all(np.max(abs(x)) > 0.01 for x in cuts)
        save(name + "_AB", np.concatenate(cuts))
        save(name + "_v0.5.1", clip(pair[1], 0, 90))
    for mode in MODES:
        pair = [read(f"{mode}-{v}", ROOT) for v in versions]
        save(mode + "_AB", np.concatenate([clip(x, 0, 30) for x in pair]))
        for version, audio in zip(("v0.5.0", "v0.5.1"), pair):
            save(mode + "_" + version, clip(audio, 0, 90))
    archive = ROOT / "SANJO-1_v0.5.1_WAV.zip"
    with ZipFile(archive, "w", ZIP_STORED) as z:
        for path in sorted(paths):
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert z.testzip() is None and len(z.namelist()) == len(paths)


if __name__ == "__main__":
    main()
