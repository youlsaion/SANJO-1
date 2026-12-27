"""Run after sh tools/render_gestures.sh (NumPy)."""
from pathlib import Path
import wave
from zipfile import ZipFile
import numpy as np
from listen import RATE, export
from sanmun import fade
from silk import match

ROOT = Path("build/v033")
MODES = ("Pyeongjo", "Gyemyeon", "Menari")


def read(name, root=ROOT):
    x = np.fromfile(root / (name + ".pcm"), "<i4").reshape(90*RATE, 2) / 8388608.
    assert 0.01 < np.max(abs(x)) < 1
    return x


def package(root, version, takes, extra=()):
    out = root / "wav"
    out.mkdir(parents=True, exist_ok=True)
    files = []

    def save(name, x, parts=1):
        assert np.isfinite(x).all() and 0.01 < np.max(abs(x)) < 1
        export(out, name, x)
        path = out / (name + ".wav")
        with wave.open(str(path)) as w:
            assert w.getparams()[:4] == (2, 2, RATE, len(x))
            samples = np.frombuffer(w.readframes(len(x)), "<i2")
            assert -32768 < samples.min() < 0 < samples.max() < 32767
            power = np.mean(samples.astype(float).reshape(parts, -1)**2, axis=1)
            assert np.ptp(10 * np.log10(power)) < 0.01
        files.append(path)

    dry, solo, mix = [], [], []
    for stem, direct, wet, full in takes:
        dry.append(direct)
        solo.append(wet)
        clip = fade(full[10*RATE:40*RATE].copy(), 1.5)
        clip[:RATE//8] *= np.linspace(0, 1, RATE//8)[:, None]
        mix.append(clip)
        save("Full_" + stem, fade(full, 2))

    for i, (label, clips) in enumerate(zip(("Dry", "Solo", "Mix"), (dry, solo, mix)), 1):
        matched = match(clips)
        save(f"0{i}_{label}_AB", np.concatenate(matched), 6)
        for j, mode in enumerate(MODES):
            save(f"{mode}_{label}_AB", np.concatenate(matched[2*j:2*j+2]), 2)
    save("04_Dry_v" + version.replace(".", ""), np.concatenate(match(dry[1::2])), 3)
    for name, clips in extra:
        save(name, np.concatenate(match(clips)), len(clips))
    archive = root / f"SANJO-1_v{version}_WAV.zip"
    with ZipFile(archive, "w") as z:
        for f in sorted(files):
            z.write(f, f.name)
    with ZipFile(archive) as z:
        assert len(z.namelist()) == 19 + len(extra) and z.testzip() is None


def studies():
    for mode in MODES:
        for v in ("v032", "v033"):
            stem = f"{mode}-{v}"
            x = np.fromfile(ROOT / (stem + ".f32"), "<f4").astype(float)
            assert len(x) == 12*RATE
            start = int(10.5 * RATE)
            yield (stem, fade(np.column_stack([x, x]), 0.15),
                   fade(read(stem+"-solo")[start:start+20*RATE], 1), read(stem))


if __name__ == "__main__":
    package(ROOT, "0.3.3", studies())
