"""Package the v0.1 and v0.2 DSP renders from tools/render_sigimsae.sh."""
from pathlib import Path
import wave
from zipfile import ZipFile

import numpy as np

from listen import RATE, export

ROOT = Path("build/v02")
OUT = ROOT / "wav"


def read(name, seconds):
    pcm = np.fromfile(ROOT / (name + ".pcm"), dtype="<i4")
    audio = pcm.reshape(seconds * RATE, 2).astype(float) / 8388608
    assert 0.01 < np.max(np.abs(audio)) < 1
    return audio


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = {}
    clips = []
    for mode in ("Pyeongjo", "Gyemyeon", "Menari"):
        for version in (1, 2):
            audio = read(f"{mode}-0{version}", 90)
            name = f"SANJO-1_v0.{version}_{mode}"
            audio[-2 * RATE:] *= np.linspace(1, 0, 2 * RATE)[:, None]
            export(OUT, name, audio)
            files[name] = 90
            clip = audio[:20 * RATE].copy()
            clip[-RATE // 2:] *= np.linspace(1, 0, RATE // 2)[:, None]
            clips.append(clip * (0.1 / np.sqrt(np.mean(clip ** 2))))

    comparison = np.concatenate(clips)
    comparison *= min(1, 0.92 / np.max(np.abs(comparison)))
    export(OUT, "01_AB_v0.1_v0.2", comparison)
    files["01_AB_v0.1_v0.2"] = 120
    solo = np.concatenate([read(f"solo-{depth}", 8) for depth in (0, 50, 100)])
    export(OUT, "02_Sigimsae_0_50_100", solo * (0.46 / np.max(np.abs(solo))))
    files["02_Sigimsae_0_50_100"] = 24

    with ZipFile(ROOT / "SANJO-1_v0.2_WAV.zip", "w") as bundle:
        for stem, seconds in files.items():
            path = OUT / (stem + ".wav")
            with wave.open(str(path)) as f:
                assert f.getparams()[:4] == (2, 2, RATE, seconds * RATE)
                samples = np.frombuffer(f.readframes(f.getnframes()), "<i2")
                assert -32768 < samples.min() < 0 < samples.max() < 32767
            bundle.write(path, path.name)
    with ZipFile(ROOT / "SANJO-1_v0.2_WAV.zip") as bundle:
        assert bundle.testzip() is None


if __name__ == "__main__":
    main()
