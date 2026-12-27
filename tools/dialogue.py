"""Run after sh tools/render_dialogue.sh. Requires NumPy."""
from pathlib import Path
import wave
from zipfile import ZipFile, ZIP_STORED
import numpy as np
from gestures import MODES, read
from nature import clip
from listen import RATE, export

ROOT = Path("build/v07")
OUT = ROOT / "wav"


def main():
    OUT.mkdir(exist_ok=True)
    paths = []

    def save(name, audio):
        assert np.isfinite(audio).all() and np.max(abs(audio)) < 1
        export(OUT, name, audio)
        path = OUT / (name + ".wav")
        with wave.open(str(path)) as f:
            assert (f.getnchannels(), f.getsampwidth(), f.getframerate(),
                    f.getnframes()) == (2, 2, RATE, len(audio))
            assert len(f.readframes(len(audio))) == 4 * len(audio)
        paths.append(path)

    for name in ("Sanmun", *MODES, "Yukja"):
        pair = [read(f"{name}-{v}", ROOT) for v in ("v061", "v07")]
        for version, x in zip(("0.6.1", "0.7.0"), pair):
            save(f"{name}_v{version}", clip(x, 0, 90))
        save(name + "_AB", np.concatenate([clip(x, 0, 45) for x in pair]))
        if name == "Pyeongjo":
            save("Dialogue_AB", np.concatenate([clip(x, 10, 15) for x in pair]))
            assert np.array_equal(pair[0][:10*RATE], pair[1][:10*RATE])
            for v in ("v061", "v07"):
                notes = np.loadtxt(ROOT / f"{name}-{v}.csv", delimiter=",")
                assert set(notes[:, 1]) == {0, 1, 9}
                print(v, "onsets", len(notes))
    save("Yeobaek_15_55_85", np.concatenate([
        clip(read(name + "-v07", ROOT), 0, 36)
        for name in ("Space15", "Pyeongjo", "Space85")]))
    archive = ROOT / "SANJO-1_v0.7.0_WAV.zip"
    with ZipFile(archive, "w", ZIP_STORED) as z:
        for path in paths:
            z.write(path, path.name)
    with ZipFile(archive) as z:
        assert z.testzip() is None and len(z.namelist()) == len(paths)


if __name__ == "__main__":
    main()
