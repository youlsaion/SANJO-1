"""SANJO-1 breath comparisons. Run after sh tools/render_breath.sh."""
from pathlib import Path
from zipfile import ZipFile
import wave
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from sanmun import fade
from silk import match

ROOT = Path("build/v04")
VERSIONS = ("v035", "v04")
OUT = ROOT / "wav"


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = []

    def save(name, x, parts=1):
        assert np.isfinite(x).all() and 0.01 < np.max(abs(x)) < 1
        export(OUT, name, x)
        path = OUT / (name + ".wav")
        with wave.open(str(path)) as w:
            assert w.getparams()[:4] == (2, 2, RATE, len(x))
            y = np.frombuffer(w.readframes(len(x)), "<i2").reshape(parts, -1)
            assert -32768 < y.min() < 0 < y.max() < 32767
            assert np.ptp(10 * np.log10(np.mean(y.astype(float)**2, axis=1))) < 0.01
        files.append(path)

    def comparison(name, clips):
        save(name, np.concatenate(match(clips)), len(clips))

    def take(name, seconds):
        return fade(read(name, ROOT)[:seconds*RATE].copy(), 1.0)

    for mode in MODES:
        pair = []
        for rev in VERSIONS:
            stem = f"{mode}-{rev}"
            pair.append(take(stem, 40))
            save("Full_" + stem, take(stem, 90))
        comparison(mode + "_AB", pair)

    comparison("01_Yeobaek_0_50_100", [take(key, 36) for key in
               ("space-0", "Gyemyeon-v04", "space-100")])
    comparison("02_Jangdan", [take(f"rhythm-{j}", 23) for j in range(4)])
    # Preserve level differences when comparing quiet air against silence.
    save("03_Baram_0_85", np.concatenate([take(f"air-{b}", 10) for b in (0, 85)]))
    for j, name in enumerate(("Free", "Jinyang", "Gutgeori", "Semachi")):
        save("Jangdan_" + name, take(f"rhythm-{j}", 90))
    archive = ROOT / "SANJO-1_v0.4.0_WAV.zip"
    with ZipFile(archive, "w") as z:
        for f in sorted(files):
            z.write(f, f.name)
    with ZipFile(archive) as z:
        assert len(z.namelist()) == 16 and z.testzip() is None


if __name__ == "__main__":
    main()
