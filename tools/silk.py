"""Package the offline FM-1 DSP comparisons after sh tools/render_silk.sh."""
from pathlib import Path
import wave
from zipfile import ZipFile
import numpy as np
from listen import RATE, export
from sanmun import fade

ROOT = Path("build/v032")
OUT = ROOT / "wav"


def match(clips):
    # Keep RMS identical across takes, with one common peak ceiling.
    unit = [x / np.sqrt(np.mean(x*x)) for x in clips]
    gain = min(0.11, 0.91 / max(np.max(abs(x)) for x in unit))
    return [x * gain for x in unit]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = []

    def save(name, x):
        assert np.isfinite(x).all() and 0.01 < np.max(abs(x)) < 1
        export(OUT, name, x)
        path = OUT / (name + ".wav")
        with wave.open(str(path)) as w:
            assert w.getparams()[:4] == (2, 2, RATE, len(x))
            samples = np.frombuffer(w.readframes(len(x)), "<i2")
            assert -32768 < samples.min() < 0 < samples.max() < 32767
        files.append(path)

    def read(name):
        x = np.fromfile(ROOT / (name + ".pcm"), "<i4").reshape(90*RATE, 2) / 8388608.
        assert 0.01 < np.max(abs(x)) < 1
        return x

    dry = []
    for stage in ["reference", "silk", "anjok", "sanjo"]:
        x = np.fromfile(ROOT / (stage + ".f32"), "<f4").astype(float)
        assert len(x) == 12*RATE
        dry.append(fade(np.column_stack([x, x]), 0.15))
    dry = match(dry)
    for n, (name, x) in enumerate(zip(["v031", "Silk", "Anjok", "v032"], dry), 1):
        save(f"0{n}_Dry_{name}", x)
    save("05_Dry_ABCD", np.concatenate(dry))
    save("06_Dry_AB", np.concatenate([dry[0], dry[-1]]))
    solo, mix = [], []
    for i, version in enumerate(["reference", "sanjo"]):
        start = int(10.5 * RATE)
        solo.append(fade(read(version + "-solo")[start:start+20*RATE], 1))
        x = read(version)
        mix.append(fade(x[10*RATE:40*RATE].copy(), 1.5))
        mix[-1][:RATE//8] *= np.linspace(0, 1, RATE//8)[:, None]
        save(f"{10+i}_FullMix_v03{i+1}", fade(x, 2))
    save("07_Solo_AB", np.concatenate(match(solo)))
    save("08_FullMix_AB", np.concatenate(match(mix)))
    save("09_Solo_v032", match(solo)[1])
    with ZipFile(ROOT / "SANJO-1_v0.3.2_WAV.zip", "w") as z:
        for f in sorted(files):
            z.write(f, f.name)


if __name__ == "__main__":
    main()
