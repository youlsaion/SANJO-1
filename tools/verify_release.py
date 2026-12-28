# SPDX-License-Identifier: MPL-2.0
"""Validate local artifacts without opening a MIDI port."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'base/tools'))
from firmware_json import flash_ids
from fm1_install import load_package


def verify(path, version, manifest=None):
    m = re.fullmatch(r'(\d{1,2})\.(\d{1,2})\.(\d{1,2})(?:-[A-Za-z0-9.-]+)?', version)
    if not m or path.name != f'sanjo-{version}.fwsc':
        raise ValueError('Invalid SANJO-1 package name or version')
    expected = 'FM-1_531' + ''.join(n.zfill(2) for n in m.groups())
    product, _, digest = load_package(path, False)
    if product != expected:
        raise ValueError(f'{product} != {expected}')
    meta = json.loads((ROOT / 'firmware.json').read_text('utf8'))
    if (meta['id'], meta['name'], meta['source'], meta['hardware']['models'],
            meta['hardware']['flash']) != ('sanjo', 'SANJO-1', 'https://github.com/youlsaion/SANJO-1',
                                           ['FM-1'], flash_ids()):
        raise ValueError('Wrong project, model or flash configuration')
    if manifest and json.loads(manifest.read_text('utf8')) != meta:
        raise ValueError('Generated manifest differs from firmware.json')
    sidecar = Path(str(path) + '.sha256')
    if path.parent.resolve() == ROOT / 'firmware' and not sidecar.is_file():
        raise ValueError('Missing checksum')
    if sidecar.exists() and sidecar.read_text('ascii').strip() != f'{digest.hex()}  {path.name}':
        raise ValueError('Incorrect checksum')
    print(product, digest.hex(), *flash_ids())


if __name__ == '__main__':
    verify(Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3]) if len(sys.argv) > 3 else None)
