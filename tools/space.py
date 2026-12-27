"""Level-matched spatial comparisons. Run after sh tools/render_space.sh."""
from pathlib import Path
from zipfile import ZipFile
import wave
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from sanmun import fade
from silk import match

ROOT = Path("build/v035")
VERSIONS = ("v034", "v035")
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

    dry = [read("dry-" + rev, ROOT) for rev in VERSIONS]
    assert np.array_equal(*dry)
    solos = []
    for part, start in (("jing", 0), ("daegeum", 13.9), ("gayageum", 10.5)):
        offset = int(start * RATE)
        pair = []
        for rev in VERSIONS:
            x = read(f"{part}-{rev}", ROOT)[offset:offset+12*RATE].copy()
            if offset:
                x[:441] *= np.linspace(0, 1, 441)[:, None]
            pair.append(fade(x, 0.6))
        comparison(part + "_AB", pair)
        solos.extend(pair)
    comparison("01_Instruments_AB", solos)
    mixes = []
    for mode in MODES:
        pair = []
        for rev in VERSIONS:
            x = read(f"{mode}-{rev}", ROOT)
            pair.append(fade(x[:30*RATE].copy(), 1))
            save("Full_" + mode + "-" + rev, fade(x, 2))
        comparison(mode + "_AB", pair)
        mixes.extend(pair)
    comparison("02_Modes_AB", mixes)
    stages = []
    for x in (dry[0], read("Gyemyeon-v034", ROOT), read("Gyemyeon-v035", ROOT)):
        clip = x[10*RATE:30*RATE].copy()
        clip[:4410] *= np.linspace(0, 1, 4410)[:, None]
        stages.append(fade(clip, 1))
    comparison("03_Dry_v034_v035", stages)
    archive = ROOT / "SANJO-1_v0.3.5_WAV.zip"
    with ZipFile(archive, "w") as z:
        for f in sorted(files):
            z.write(f, f.name)
    with ZipFile(archive) as z:
        assert len(z.namelist()) == 15 and z.testzip() is None


if __name__ == "__main__":
    main()
