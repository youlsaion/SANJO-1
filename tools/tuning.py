"""WAV release candidates for the Sanmun timbre comparison (NumPy)."""
from pathlib import Path
import wave
from zipfile import ZipFile

import numpy as np

from listen import RATE, export
from sanmun import fade

ROOT = Path("build/v031")
OUT = ROOT / "wav"
VERSIONS = (("v03", "v0.3"), ("v031", "v0.3.1"))


def read(part, rev):
    x = np.fromfile(ROOT / f"{part}-{rev}.pcm", "<i4").reshape(90 * RATE, 2)
    audio = x.astype(float) / 8388608
    assert np.max(abs(audio)) < 1 and np.isfinite(audio).all()
    return audio


def compare(clips):
    joined = np.concatenate([x * (0.1 / np.sqrt(np.mean(x * x))) for x in clips])
    return joined * min(1, 0.92 / np.max(abs(joined)))


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = {}

    def save(name, x):
        assert np.isfinite(x).all() and 0.01 < np.max(abs(x)) < 1
        export(OUT, name, x)
        path = OUT / (name + ".wav")
        with wave.open(str(path)) as wav:
            assert wav.getparams()[:4] == (2, 2, RATE, len(x))
            samples = np.frombuffer(wav.readframes(len(x)), "<i2")
            assert -32768 < samples.min() < 0 < samples.max() < 32767
        files[path.name] = path

    solo, ensemble = [], []
    for label, start, length in (("Jing", 0, 15), ("Daegeum", 14, 24), ("Gayageum", 10.5, 20)):
        for rev, version in VERSIONS:
            offset = int(start * RATE)
            x = read(label.lower(), rev)[offset:offset + length * RATE]
            solo.append(fade(x[:12 * RATE].copy(), 0.6))
            fade(x, 1.4)
            save(label + "_" + version, x * (0.7 / np.max(abs(x))))
    save("01_Instruments_AB", compare(solo))
    for mode in ("Gyemyeon", "Pyeongjo", "Menari"):
        for rev, version in VERSIONS:
            x = read(mode, rev)
            ensemble.append(fade(x[:30 * RATE].copy(), 0.6))
            save(f"SANJO-1_{version}_{mode}", fade(x, 2))
    save("02_Sanmun_AB", compare(ensemble))
    archive = ROOT / "SANJO-1_v0.3.1_WAV.zip"
    with ZipFile(archive, "w") as bundle:
        for name, path in sorted(files.items()):
            bundle.write(path, name)
    with ZipFile(archive) as bundle:
        assert len(bundle.namelist()) == 14 and bundle.testzip() is None


if __name__ == "__main__":
    main()
