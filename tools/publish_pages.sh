#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
cd "$(dirname "$0")/.."
version=${1:?Supply the release version without v}
python3 tools/verify_release.py "firmware/sanjo-$version.fwsc" "$version"
sh build.sh --web --release "$version"
node tests/host/emu_test.mjs app/build/emu/app.wasm
node tests/host/pages_test.mjs app/build/emu/app.wasm
python3 tools/make_pages.py "$version"
echo "Preview: python3 -m http.server 8000 --bind 127.0.0.1 --directory build/pages"
[ "${2:-}" = --publish ] || exit 0
[ "$(gh api repos/youlsaion/SANJO-1/releases/latest --jq .tag_name)" = "v$version" ] || exit 1
gh workflow run pages.yml --repo youlsaion/SANJO-1 --ref main
