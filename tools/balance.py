"""Build v0.4.1 comparisons from host renders and optional FM-1 USB takes."""
import shutil
import wave
from pathlib import Path
from zipfile import ZipFile
import numpy as np
from gestures import MODES, read
from listen import RATE, export
from sanmun import fade

ROOT = Path('build/v041')
OUT = ROOT / 'wav'


def usb(tag):
    path = ROOT / (tag + '.wav')
    with wave.open(str(path)) as f:
        assert f.getparams()[:3] == (2, 2, RATE)
        x = np.frombuffer(f.readframes(f.getnframes()), '<i2').reshape(-1, 2) / 32768.
    lines = (ROOT / (tag + '.txt')).read_text().splitlines()
    assert not any('OVERFLOW' in m for m in lines)
    events = [(float(t), int(c)) for t, c, op, _, v in map(str.split, lines)
              if op == 'note_on' and int(v)]
    first = [next(t for t, ch in events if ch == c) for c in (9, 0, 1)]
    assert len(x) >= 60*RATE and np.max(abs(x)) < 1
    return x, first


def clip(x, start, seconds):
    begin = round(start * RATE)
    y = x[begin:begin+seconds*RATE].copy()
    assert len(y) == seconds*RATE
    y[:441] *= np.linspace(0, 1, 441)[:, None]
    return fade(y, 0.22)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    files = []

    def save(name, x):
        assert np.isfinite(x).all() and 0 < np.max(abs(x)) < 0.999
        export(OUT, name, x)
        files.append(OUT / (name + '.wav'))

    if all((ROOT / (t+'.wav')).exists() for t in ('take040','take041')):
        takes = [usb(t) for t in ('take040','take041')]
        # Common gain preserves the mix differences. No per-take normalization.
        gain = 0.90 / max(np.max(abs(x)) for x, _ in takes)
        print("USB common gain dB", 20*np.log10(gain))
        save('01_FM1_USB_AB', np.concatenate([clip(x, 0, 30) * gain for x, _ in takes]))
        save('02_FM1_USB_Phrases_AB', np.concatenate(
            [clip(x, first[i] - 0.16, 6) * gain for i in range(3) for x, first in takes]))
        for v, (x, _) in zip(('040','041'), takes):
            save('FM1_USB_v' + v, clip(x, 0, 60)*gain)
            raw = OUT / ('FM1_USB_v' + v + '_raw.wav')
            shutil.copyfile(ROOT / ('take'+v+'.wav'), raw)
            files.append(raw)
    for m in MODES:
        pair = [read(m+'-'+v, ROOT) for v in ('v04','v041')]
        save('Host_'+m+'_AB', np.concatenate([clip(x, 0, 30) for x in pair]))
        save('Host_'+m+'_v041', fade(pair[1], 1.5))
    isolated = []
    for part in ('jing','daegeum','gayageum'):
        for v in ('v04','v041'):
            x = read(part+'-'+v, ROOT)
            first = np.flatnonzero(np.abs(x).max(axis=1) > 0.001)[0] / RATE
            isolated.append(clip(x, max(0, first-0.15), 10))
    save('Host_Instruments_AB', np.concatenate(isolated))
    for path in files:
        with wave.open(str(path)) as f:
            assert f.getparams()[:3] == (2, 2, RATE)
            y = np.frombuffer(f.readframes(f.getnframes()), '<i2')
            assert len(y) == 2*f.getnframes() and -32768 < y.min() < 0 < y.max() < 32767
    target = ROOT / 'SANJO-1_v0.4.1_WAV.zip'
    with ZipFile(target, 'w') as z:
        for path in files:
            z.write(path, path.name)
    with ZipFile(target) as z:
        assert len(z.namelist()) == len(files) and z.testzip() is None


if __name__ == '__main__':
    main()
