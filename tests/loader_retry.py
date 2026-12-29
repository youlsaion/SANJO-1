# SPDX-License-Identifier: MPL-2.0
"""Simulate a failed page program in the pinned loader's fake flash, then retry."""
from pathlib import Path
import subprocess
import sys
import tempfile

src = Path('base/tests/ldr_test.c').read_text()
hooks = {
    'static int ldr_prog(uint32_t off, const void *p, uint32_t n)\n{':
        'static int ldr_prog(uint32_t off, const void *p, uint32_t n)\n{\n'
        '    if (inject && erases >= 2) { fault = 1; return -1; }',
    'static uint8_t nor[': 'static int inject = 1, fault;\nstatic uint8_t nor[',
    '    rc = ldr_session();\n    printf("  rc': '''    rc = ldr_session();
    bad += check("program failure reported", fault && rc != 0);
    bad += check("retry marker retained", !record_cleared && nor[0xE4F06] == 0x41);
    bad += check("boot area unchanged after failure", !memcmp(nor, head, sizeof head));
    inject = 0;
    rx_full = 0;
    rc = ldr_session();
    printf("  rc''',
}
for needle, replacement in hooks.items():
    if src.count(needle) != 1:
        raise RuntimeError('Review loader test harness changes: ' + needle)
    src = src.replace(needle, replacement)
with tempfile.TemporaryDirectory() as tmp:
    c = Path(tmp) / 'retry.c'
    exe = Path(tmp) / 'retry'
    c.write_text(src)
    subprocess.run(['cc', '-w', '-Ibase/tests', str(c), '-o', str(exe)], check=True)
    subprocess.run([str(exe), sys.argv[1], sys.argv[2]], check=True, timeout=30)
