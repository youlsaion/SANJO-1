"""Run after sh tools/render_nature.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile, ZIP_STORED
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from sanmun import fade

ROOT = Path("build/v05")
OUT = ROOT / "wav"


def clip(audio, start, length):
    part = audio[start * RATE:(start + length) * RATE].copy()
    if start:
        part[:441] *= np.linspace(0, 1, 441)[:, None]
    return fade(part, 0.5)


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

    for i, mode in enumerate(MODES):
        old, new = [read(mode + "-" + v, ROOT) for v in ("v041", "v05")]
        save(f"{1 + i:02}_{mode}_AB", np.concatenate([clip(x, 0, 30) for x in (old, new)]))
        for j, (v, audio) in enumerate((("v0.4.1", old), ("v0.5.0", new))):
            save(f"{6 + 2*i + j:02}_{mode}_{v}", clip(audio, 0, 90))

    parts = []
    for mask, name, start in [(4, "Chime", 4), (2, "Stream", 0),
                              (1, "Leaves", 0), (7, "Courtyard", 0)]:
        audio = read(f"solo-{mask}", ROOT)
        parts.append(clip(audio, start, 10))
        save(name, clip(audio, 0, 90))
    save("04_Nature", np.concatenate(parts))
    # Keep the music, ducking and reverb active for a closer listen.
    save("05_Courtyard_AB", np.concatenate([clip(read("Pyeongjo-" + v, ROOT), 3, 8)
                                           for v in ("v041", "v05")]))
    archive = ROOT / "SANJO-1_v0.5.0_WAV.zip"
    with ZipFile(archive, "w", ZIP_STORED) as z:
        for path in sorted(paths):
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert z.testzip() is None and len(z.namelist()) == len(paths)


if __name__ == "__main__":
    main()
