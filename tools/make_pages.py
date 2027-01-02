# SPDX-License-Identifier: MPL-2.0
"""Assemble a static Pages tree from verified files, without an installer."""
import argparse
import json
import re
import shutil
from pathlib import Path
from tempfile import TemporaryDirectory
from verify_release import ROOT, verify

# Stable image keys are independent of the displayed piece titles.
SCENES = [
    ("산문", "Sanmun", "Mountain Temple"),
    ("강산", "River", "Winding River"),
    ("설경", "Snow", "Winter Lights"),
    ("해무", "Sea", "Sea Mist"),
    ("궁", "Palace", "Royal Palace"),
    ("우중", "Rain", "Night Rain"),
    ("월하", "Moon", "Moonlight"),
    ("죽림", "Bamboo", "Bamboo Grove"),
    ("서울", "Seoul", "Seoul"),
]
FIELDS = ["시김새 Sigimsae", "여백 Yeobaek", "바람 Baram", "풍경 Punggyeong", "계곡물 Stream", "잎새 Leaves"]


def scenes(version):
    legacy = version in {'1.0.0-RC1', '1.0.0-RC1A', '1.0.0-RC1B', '1.0.0-RC1C', '1.0.0-RC1D'}
    return [(key + '.png', f'{ko} {key if legacy else title}') for ko, key, title in SCENES]


def scene_folder(version):
    if "-" not in version or version in ("1.0.0-RC1H", "1.0.0-RC2", "1.0.0-RC2A", "1.0.0", "1.0.1"):  # Same nine landscapes.
        return ROOT / "docs/img/rc1g"
    if version in ('1.0.0-RC1E', '1.0.0-RC1F', '1.0.0-RC1G'):
        return ROOT / 'docs/img' / version.split('-')[-1].lower()
    return ROOT / 'docs/img' / ('rc1' if version == '1.0.0-RC1' else
                                'rc1d' if version == '1.0.0-RC1D' else 'rc1a')


def logo():
    rows = (ROOT / 'app/cover_logo.inc').read_text().splitlines()
    pixels = []
    for y, row in enumerate(rows):
        for x, level in enumerate(map(int, re.findall(r'\d+', row))):
            if level:
                pixels.append(f'<rect x="{x}" y="{y}" width="1" height="1" opacity="{level/16}"/>')
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 96 31" '
            'fill="#c5dfef" shape-rendering="crispEdges">' + ''.join(pixels) + '</svg>')


def build(version, wasm, dest):
    package = ROOT / f'firmware/sanjo-{version}.fwsc'
    verify(package, version)
    if version.upper().encode('ascii') + bytes(1) not in wasm.read_bytes():
        raise ValueError('Build the matching release emulator first')
    with TemporaryDirectory(dir=dest.parent) as folder:
        out = Path(folder)
        shutil.copytree(ROOT / 'web/site', out, dirs_exist_ok=True)
        for asset in (package, Path(str(package)+'.sha256'), ROOT / f'docs/SANJO-1-{version}.pdf'):
            shutil.copyfile(asset, out / asset.name)
        shutil.copyfile(out / f'SANJO-1-{version}.pdf', out / 'SANJO-1.pdf')
        (out / 'emu').mkdir()
        shutil.copyfile(wasm, out / 'emu/app.wasm')
        shutil.copyfile(ROOT / 'docs/img/sanjo-1.png', out / 'cover.png')
        video = json.loads((ROOT / 'fmhub.json').read_text('utf8'))['video']
        thumb = ROOT / 'docs/youtube-1.0.5.jpg'
        shutil.copyfile(thumb if thumb.exists() else ROOT / 'docs/youtube.jpg', out / 'youtube.jpg')
        (out / 'mark.svg').write_text(logo(), encoding='utf8')
        buttons = []
        for name, scene in scenes(version):
            shutil.copyfile(scene_folder(version) / name, out / name)
            buttons.append(f'<button class="piece"><img src="{name}" alt="">{scene}</button>')
        knobs = ''.join(f'<label>{field}<input type="range" min="0" max="100"><output></output></label>'
                        for field in FIELDS)
        page = out / 'index.html'
        html = page.read_text('utf8').replace('__VERSION__', version)
        html = html.replace('__VIDEO__', video)
        html = html.replace('__FIRST__', scenes(version)[0][1])
        page.write_text(html.replace('__PIECES__', ''.join(buttons)).replace('__CONTROLS__', knobs),
                        encoding='utf8')
        (out / '.nojekyll').touch()
        if dest.exists():
            if dest.is_symlink() or not (dest / '.nojekyll').is_file():
                raise ValueError('Refusing to replace unrelated output')
            shutil.rmtree(dest)
        out.rename(dest)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('version')
    parser.add_argument('--wasm', type=Path, default=ROOT / 'app/build/emu/app.wasm')
    args = parser.parse_args()
    (ROOT / 'build').mkdir(exist_ok=True)
    build(args.version, args.wasm, ROOT / 'build/pages')
