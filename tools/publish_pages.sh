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
remote=$(git remote get-url origin)
case "$remote" in
  https://github.com/youlsaion/SANJO-1|https://github.com/youlsaion/SANJO-1.git|git@github.com:youlsaion/SANJO-1.git) ;;
  *) echo "Unexpected Pages remote" >&2; exit 1 ;;
esac
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
git clone --depth 1 --single-branch --branch gh-pages "$remote" "$tmp/site"
git -C "$tmp/site" rm -qr --ignore-unmatch -- .
cp -R build/pages/. "$tmp/site/"
git -C "$tmp/site" add -A
git -C "$tmp/site" diff --cached --quiet && exit 0
git -C "$tmp/site" commit -m "SANJO-1 v$version"
git -C "$tmp/site" push origin HEAD:gh-pages
