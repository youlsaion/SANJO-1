"""Run after sh tools/render_bamboo.sh. Keep the DSP's relative levels."""
from pathlib import Path
import wave
import numpy as np
from gestures import read
from listen import RATE, export
from nature import clip

out = Path("build/v082")
notes = np.loadtxt(out / "Bamboo.csv", delimiter=",")
assert np.all(notes[:, 1] == 0) and np.all(np.isin(notes[:, 2], [64, 67, 69, 71, 74, 76]))
assert 2 < notes[0, 0] < 3 and np.any(np.diff(notes[:, 0]) > 6)
bamboo = read("Bamboo", out)
sanmun = read("Sanmun", out)
assert np.std(bamboo[:2 * RATE]) > 0.0001
# Finish in the wind before the next breath at 87.5 seconds.
for name, audio in [
    ("Bamboo", clip(bamboo, 0, 86)),
    ("Sanmun_Bamboo_AB", np.concatenate([clip(sanmun, 0, 30), clip(bamboo, 0, 30)])),
]:
    export(out, name, audio)
    with wave.open(str(out / (name + ".wav"))) as wav:
        assert wav.getparams()[:4] == (2, 2, RATE, len(audio))
