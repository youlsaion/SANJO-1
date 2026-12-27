"""Stage the FM-1 loader's LCD branding without changing the pinned submodule."""
from pathlib import Path
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def thumbnail():
    # Encode 2x2 blocks as palette indices. The loader runs entirely from RAM.
    words = [int(x, 16) for x in (ROOT / "app/title_pixels.inc").read_text().split(",") if x.strip()]
    assert len(words) == 240 * 240
    indices, colors = [], {}
    for y in range(0, 240, 2):
        for x in range(0, 240, 2):
            block = [words[y * 240 + x + d] for d in (0, 1, 240, 241)]
            r, g, b = [sum((v >> shift) & mask for v in block) // 4
                       for shift, mask in ((11, 31), (5, 63), (0, 31))]
            key = g // 8
            colors.setdefault(key, []).append((r, g, b))
            indices.append(key)
    palette = []
    lookup = {}
    for key, group in colors.items():
        lookup[key] = len(palette)
        r, g, b = [sum(channel) // len(group) for channel in zip(*group)]
        palette.append((r << 11) | (g << 5) | b)
    packed = [lookup[a] | (lookup[b] << 4) for a, b in zip(indices[::2], indices[1::2])]
    return ("static const uint16_t sanjo_palette[] = {" + ",".join(map(str, palette)) +
            "};\nstatic const uint8_t sanjo_index[] = {\n" +
            "".join(",".join(str(k) for k in packed[i:i+120]) + ",\n"
                    for i in range(0, len(packed), 120)) + "};\n")


def stage(base):
    shutil.copytree(ROOT / "base", base, ignore=shutil.ignore_patterns(".git", "__pycache__", "build"))
    screen = base / "bsp/loader/ldr_screen.c"
    source = screen.read_text()
    for name, value in dict(BG="0x08A4", FG="0xFFBD", BAR="0xFD8B", TRACK="0x322A",
                            BIG_Y=128, SMALL_Y=156, POWER_Y=175, BAR_Y=197, PC_Y=218).items():
        macro = "#define SCR_" + name + " "
        source, count = re.subn("^" + macro + ".*$", macro + str(value) + "u", source, flags=re.M)
        if count != 1:
            raise ValueError(macro)
    anchor = "    scr_fill(0, 0, 240, 240, SCR_BG);"
    if source.count(anchor) != 1:
        raise ValueError("Check the FM-1 loader display initialization")
    screen.write_text(source.replace(anchor, anchor + """
    {
        #include "sanjo_index.h"
        scr_window(60, 2, 179, 121);
        for (uint32_t y = 0; y < 120; y += 30) {
            for (uint32_t i = 0; i < 3600; i++)
                scr_strip[i] = scr_swap(sanjo_palette[(sanjo_index[y * 60 + i / 2] >> (4 * (i & 1))) & 15]);
            scr_data(scr_strip, 7200);
        }
    }"""))
    screen.with_name("sanjo_index.h").write_text(thumbnail())


def main(args):
    if "--host" in args or "--web" in args:
        return subprocess.call([sys.executable, ROOT / "base/tools/build.py", *args])
    with tempfile.TemporaryDirectory(dir=ROOT) as tmp:
        base = Path(tmp) / "base"
        stage(base)
        if args[0] == "--test-screen":
            exe = Path(tmp) / "screen"
            subprocess.run([os.environ.get("CC", "cc"), "-std=c99", "-I", base / "bsp/tests",
                            ROOT / "tests/title_screen.c", "-o", exe], check=True)
            subprocess.run([exe], check=True)
            return subprocess.call([exe, "capture"], cwd=args[1])
        result = subprocess.call([sys.executable, base / "tools/build.py", *args])
        # Keep compatibility with the five-sector OTA staging area in fm1-base.
        loader = ROOT / "app/build/loader/ota.bin"
        if not result and loader.stat().st_size > 0x5000 - 0x200:
            raise SystemExit("Loader exceeds the legacy FM-1 staging area")
        return result


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
