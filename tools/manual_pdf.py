# SPDX-License-Identifier: MPL-2.0
"""Generate the bilingual field guide from docs/GUIDE.md."""
import argparse
from pathlib import Path
from reportlab.lib.pagesizes import A4
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen.canvas import Canvas
from make_pages import ROOT, scenes, scene_folder

parser = argparse.ArgumentParser()
parser.add_argument('regular')
parser.add_argument('bold')
args = parser.parse_args()
for name, file in [('Body', args.regular), ('Head', args.bold)]:
    pdfmetrics.registerFont(TTFont(name, file))
docs = ROOT / 'docs'
title, *pages = (docs / 'GUIDE.md').read_text('utf8').split('\n## ')
version = title.strip().split('· v')[1]
pdf = Canvas(str(docs / f'SANJO-1-{version}.pdf'), pagesize=A4, invariant=1)
pdf.setTitle(title.strip('# \n'))
ink, teal, gold = '#152d3b', '#395969', '#91572b'


def line(x, y, s, size=11, font='Body', color=ink):
    pdf.setFillColor(color)
    pdf.setFont(font, size)
    pdf.drawString(x, y, s)


def paragraph(s, y, english):
    size = 10.4 if english else 11
    text = ''
    for word in s.split() + ['']:
        candidate = (text + ' ' + word).strip()
        if not word or pdfmetrics.stringWidth(candidate, 'Body', size) > 498:
            line(48, y, text, size, 'Body', teal if english else ink)
            y -= 16
            text = word
        else:
            text = candidate
    return y - 4


for i, page in enumerate(pages, 1):
    header, *body = page.splitlines()
    line(48, 790, 'SANJO-1     /     ' + version, 11, 'Head', gold)
    line(449, 790, 'M-VAVE    FM-1', 10, 'Head', teal)
    line(48, 744, header, 23, 'Head')
    y = 706
    if i == 1:
        pdf.drawImage(str(docs / 'img/sanjo-1.png'), 168, 446, 260, 260)
        y = 431
    if i == 2:
        for j, (filename, scene) in enumerate(scenes(version)):
            x, top = 85 + (j % 3) * 153, 711 - (j // 3) * 151
            pdf.drawImage(str(scene_folder(version) / filename), x, top-120, 120, 120)
            line(x, top-134, scene, 9, 'Head')
        y = 260
    for s in body:
        if not s:
            continue
        if s.startswith('### '):
            line(48, y-14, s[4:], 13, 'Head', gold)
            y -= 36
        elif s.startswith('    '):
            line(48, y, s.strip(), 9, 'Courier', teal)
            y -= 15
        else:
            y = paragraph(s.replace('**EN** ·', 'EN  ·'), y, s.startswith('**EN**'))
    if y < 44:
        raise ValueError((i, y))
    pdf.setStrokeColor('#cad3d5')
    pdf.line(48, 46, 546, 46)
    line(48, 26, 'I-ON SIDE-B     /     산조    ·    FIELD GUIDE', 9, 'Head', teal)
    line(498, 26, f'{i:02}  /  {len(pages):02}', 9, 'Body', teal)
    pdf.showPage()
pdf.save()
