"""Check project Markdown for missing Korean or English prose (Python 3)."""
# SPDX-License-Identifier: MPL-2.0
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def documents():
    files = subprocess.check_output(
        ["git", "ls-files", "--cached", "--others", "--exclude-standard", "-z"],
        cwd=ROOT,
    )
    for name in files.decode("utf-8").split("\0"):
        path = ROOT / name
        if path.suffix.lower() in {".md", ".markdown", ".mdx"} and path.is_file():
            yield path


def sections(text):
    """Ignore fenced code, comments, URLs, image captions and inline code."""
    text = re.sub(r"<!--.*?-->", lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
    start, body, fence = 1, [], ""
    for i, line in enumerate(text.splitlines(), 1):
        stripped = line.lstrip()
        if fence:
            if stripped.startswith(fence) and not stripped.rstrip().strip(fence[0]):
                fence = ""
            continue
        match = re.match(r"`{3,}|~{3,}", stripped)
        if match:
            fence = match[0]
            continue
        if re.match(r"^#{1,6}\s", line):
            yield start, "\n".join(body)
            start, body = i, []
            continue
        line = re.sub(r"!\[.*?\]\(.*?\)|`[^`]*`|<[^>]*>|https?://\S+|\]\([^)]+\)", " ", line)
        body.append(line.replace("**EN**", "").replace("**한국어**", ""))
    yield start, "\n".join(body)


def issues(text):
    checked = False
    for start, body in sections(text):
        if not re.search(r"[가-힣A-Za-z]", body):
            continue
        checked = True
        if not re.search(r"[가-힣]", body):
            yield start, "한국어 본문 필요 / Add Korean text"
        if not re.search(r"[A-Za-z]+\s+[A-Za-z]*[a-z]{2,}", body):
            yield start, "영어 요약 필요 / Add an English summary"
    if not checked:
        yield 1, "본문 필요 / Add bilingual prose"


def main():
    paths = [Path(arg) for arg in sys.argv[1:]] or sorted(documents())
    count = 0
    for path in paths:
        for line, message in issues(path.read_text(encoding="utf-8-sig")):
            print(f"{path}:{line}: {message}")
            count += 1
    print(f"{len(paths)} Markdown files, {count} issues")
    return int(count != 0)


if __name__ == "__main__":
    sys.exit(main())
