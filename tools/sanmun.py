"""Package WAVs after sh tools/render_sanmun.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile
import numpy as np
from listen import RATE, export

ROOT = Path("build/v03")
OUT = ROOT / "wav"


def read(stem):
    raw = np.fromfile(ROOT / (stem + ".pcm"), dtype="<i4")
    audio = raw.reshape(90 * RATE, 2).astype(float) / 8388608
    assert 0.01 < np.max(abs(audio)) < 1
    return audio


def fade(x, seconds):
    n = int(seconds * RATE)
    x[-n:] *= np.linspace(1, 0, n)[:, None]
    return x


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files, pairs = {}, []
    for mode in ("Gyemyeon", "Pyeongjo", "Menari"):
        for v in (2, 3):
            stem = f"SANJO-1_v0.{v}_{mode}"
            audio = fade(read(f"{mode}-0{v}"), 2)
            export(OUT, stem, audio)
            files[stem] = 90
            clip = fade(audio[:30 * RATE].copy(), 0.6)
            pairs.append(clip * (0.105 / np.sqrt(np.mean(clip ** 2))))
    ab = np.concatenate(pairs)
    ab *= min(1, 0.92 / np.max(abs(ab)))
    export(OUT, "01_AB_v0.2_v0.3", ab)
    files["01_AB_v0.2_v0.3"] = 180
    # Keep ample time for the plate and the beating pair to fade.
    for name, start, seconds in (("Jing", 0, 15), ("Daegeum", 14, 24), ("Gayageum", 10.5, 20)):
        offset = int(start * RATE)
        x = read(name.lower())[offset:offset + seconds * RATE]
        fade(x, 1.4)
        x *= 0.7 / np.max(abs(x))
        export(OUT, name, x)
        files[name] = seconds
    archive = ROOT / "SANJO-1_v0.3_WAV.zip"
    with ZipFile(archive, "w") as z:
        for stem, duration in files.items():
            path = OUT / (stem + ".wav")
            with wave.open(str(path)) as f:
                assert f.getparams()[:4] == (2, 2, RATE, duration * RATE)
                x = np.frombuffer(f.readframes(f.getnframes()), "<i2")
                assert -32768 < x.min() < 0 < x.max() < 32767
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert len(z.namelist()) == 10 and z.testzip() is None


if __name__ == "__main__":
    main()
