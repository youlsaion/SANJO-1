"""Run after sh tools/render_timbre.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile, ZIP_STORED
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from nature import clip

ROOT = Path("build/v06")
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

    versions = ("v051", "v06")
    for mode in MODES:
        pair = [read(f"{mode}-{v}", ROOT) for v in versions]
        save(mode + "_AB", np.concatenate([clip(x, 0, 30) for x in pair]))
        for version, audio in zip(("v0.5.1", "v0.6.0"), pair):
            save(mode + "_" + version, clip(audio, 0, 90))
    save("Yukja", clip(read("Yukja", ROOT), 0, 90))
    save("Menari_Tori_AB", np.concatenate([clip(read(n, ROOT), 10, 14)
                                        for n in ("Menari-v051", "descending")]))
    demos = []
    for layer, name, start in [("daegeum", "Piri", 10), ("gayageum", "Geomungo", 16),
                               ("bass", "Ajaeng", 0), ("jing", "Pyeonjong", 0)]:
        pair = [clip(read(f"{layer}-{v}", ROOT), start, 10) for v in versions]
        if name == "Pyeonjong":
            pair.append(clip(read("stone", ROOT), 0, 10))
        if name == "Ajaeng":
            pair = [x * 3 for x in pair]
        save(name + "_AB", np.concatenate(pair))
        demos.extend(pair[1:])
    save("Instruments", np.concatenate(demos))
    archive = ROOT / "SANJO-1_v0.6.0_WAV.zip"
    with ZipFile(archive, "w", ZIP_STORED) as z:
        for path in sorted(paths):
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert z.testzip() is None and len(z.namelist()) == len(paths)


if __name__ == "__main__":
    main()
