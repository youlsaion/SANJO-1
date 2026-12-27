"""Package actual sequencer performances after sh tools/render_phrases.sh."""
from pathlib import Path
from gestures import MODES, package, read
from listen import RATE
from sanmun import fade

ROOT = Path("build/v034")


def excerpt(name, seconds):
    start = int(10.5 * RATE)
    return fade(read(name, ROOT)[start:start+seconds*RATE], 0.25)


def takes():
    for mode in MODES:
        for rev in ("v033", "v034"):
            stem = f"{mode}-{rev}"
            yield (stem, excerpt(stem+"-dry", 18), excerpt(stem+"-solo", 20), read(stem, ROOT))


if __name__ == "__main__":
    density = [excerpt(key, 5) for key in ("density-10", "Gyemyeon-v034-dry", "density-85")]
    package(ROOT, "0.3.4", takes(), [("05_Density_10_40_85", density)])
