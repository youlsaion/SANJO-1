"""Run after sh tools/render_refine.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile, ZIP_STORED
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from nature import clip

ROOT = Path("build/v061")
OUT = ROOT / "wav"


def measure(version, x):
    """D2, Hanning window of 140 ms, 25 ms hop, parabolic spectral peak."""
    mono = x[int(1.2*RATE):int(14.4*RATE)].mean(axis=1)
    frames = []
    for i in range(0, len(mono)-6174, 1102):
        block = mono[i:i+6174]
        bins = abs(np.fft.rfft(block * np.hanning(6174), 65536))
        j = np.argmax(bins[89:135]) + 89
        l, c, r = np.log(bins[j-1:j+2] + 1e-15)
        hz = (j + .5*(l-r)/(l-2*c+r)) * RATE / 65536
        frames.append((1.27 + i/RATE, 1200*np.log2(hz/73.41619),
                       10*np.log10(np.mean(block*block) + 1e-16)))
    data = np.asarray(frames)
    assert np.isfinite(data).all()
    np.savetxt(ROOT / (version + "_bow.csv"), data, fmt="%.4f",
               delimiter=",", header="seconds,cents_from_D2,rms_dBFS")
    lo, hi = np.percentile(data[:, 1:], [5, 95], axis=0)
    print(version, "central 90% span in cents and dB", hi-lo,
          "peak absolute cents", abs(data[:, 1]).max())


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

    versions = ("v06", "v061")
    for mode in (*MODES, "Yukja"):
        pair = [read(f"{mode}-{v}", ROOT) for v in versions]
        save(mode + "_AB", np.concatenate([clip(x, 0, 30) for x in pair]))
        for version, audio in zip(("v0.6.0", "v0.6.1"), pair):
            save(mode + "_" + version, clip(audio, 0, 90))
    for layer, name, start, duration in [
        ("bass", "Ajaeng", 0, 15), ("daegeum", "Piri", 10, 10),
        ("gayageum", "Geomungo", 17, 8), ("jing", "Pyeonjong", 0, 9),
        ("stone", "Pyeongyeong", 0, 9)
    ]:
        pair = [read(f"{layer}-{v}", ROOT) for v in versions]
        gain = 3 if layer == "bass" else 1
        save(name + "_AB", gain * np.concatenate([clip(x, start, duration) for x in pair]))
        if layer == "bass":
            for v, x in zip(versions, pair):
                save("Ajaeng_" + v, gain * clip(x, 0, 90))
                measure(v, x)
            trial = Path("build/v06/bow/soft.pcm")
            if trial.is_file():
                soft = np.fromfile(trial, "<i4").reshape(90 * RATE, 2) / 8388608.
                save("Ajaeng_ABC", gain * np.concatenate([clip(x, 0, 15)
                     for x in (pair[0], soft, pair[1])]))
    archive = ROOT / "SANJO-1_v0.6.1_WAV.zip"
    with ZipFile(archive, "w", ZIP_STORED) as z:
        for path in sorted(paths):
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert z.testzip() is None and len(z.namelist()) == len(paths)


if __name__ == "__main__":
    main()
