# SPDX-License-Identifier: MPL-2.0
"""Check both the staged site and the files delivered to visitors."""
import argparse
import hashlib
import json
import re
import time
import urllib.request
from pathlib import Path

SITE = "https://youlsaion.github.io/SANJO-1/"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def manifest(folder, release):
    tag = release['tag_name']
    check(re.fullmatch(r'v[0-9]{1,2}\.[0-9]{1,2}\.[0-9]{1,2}', tag)
          and not release['draft'] and not release['prerelease'], 'Expected a stable release')
    version = tag[1:]
    fw = f'sanjo-{version}.fwsc'
    pdf = f'SANJO-1-{version}.pdf'
    assets = {a['name']: a['digest'] for a in release['assets'] if a['state'] == 'uploaded'}
    files = {p.relative_to(folder).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
             for p in folder.rglob('*') if p.is_file() and p.name != '.nojekyll'}
    for name in (fw, pdf):
        check(assets.get(name) == 'sha256:' + files[name], name + ' differs from GitHub Release')
    check(files['SANJO-1.pdf'] == files[pdf] and (folder/pdf).read_bytes().startswith(b'%PDF-'),
          'Bad guide alias or PDF')
    check((folder/(fw+'.sha256')).read_text().strip() == files[fw]+'  '+fw, 'Bad checksum file')
    wasm = (folder/'emu/app.wasm').read_bytes()
    check(wasm.startswith(b'\0asm') and b'SANJO-1 '+version.encode()+b'\0' in wasm,
          'Wrong WASM version')
    html = (folder/'index.html').read_text(encoding='utf8')
    for item in (tag, 'href="SANJO-1.pdf"', f'href="{fw}"', f'href="{fw}.sha256"', 'player.js'):
        check(item in html, 'Missing ' + item)
    check('emu/app.wasm' in (folder/'player.js').read_text(encoding='utf8'), 'Bad emulator link')
    return files


def public(files, attempts):
    pending = dict(files)
    for attempt in range(attempts):
        for name, digest in list(pending.items()):
            try:
                req = urllib.request.Request(SITE+('' if name == 'index.html' else name),
                                             headers={'Cache-Control':'no-cache'})
                with urllib.request.urlopen(req, timeout=20) as r:
                    if hashlib.sha256(r.read()).hexdigest() == digest:
                        del pending[name]
            except OSError as exc:
                print(name, exc)
        if not pending:
            print('Verified', len(files), 'live files at', SITE)
            return
        print('Awaiting', ', '.join(pending), flush=True)
        if attempt+1 < attempts:
            time.sleep(15)
    raise SystemExit('Pages mismatch: ' + ', '.join(pending))


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('directory', type=Path)
    parser.add_argument('release_json', type=Path)
    parser.add_argument('--live', action='store_true')
    args = parser.parse_args()
    release = json.loads(args.release_json.read_text(encoding='utf8'))
    data = manifest(args.directory, release)
    print('Staged', release['tag_name'], len(data), 'files')
    if args.live:
        public(data, 32)
