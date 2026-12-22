"""Makes src/sys/font_data.h: Liberation Sans drawn at the sizes the game's Windows 3.1 fonts had.

    python tools/mkfont.py /usr/share/fonts/truetype/liberation

Liberation Sans is as wide as Arial, letter for letter, and MS Sans Serif is close to it. The letters are drawn by
its own hinting, without smoothing, as Windows 3.1 drew them.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

FACES = [  # name, file, pixels per em, cell height, baseline from the top of the cell
    ('MS Sans Serif 8', 'Regular', 11, 13, 10),
    ('MS Sans Serif 8 italic', 'Italic', 11, 13, 10),
    ('System', 'Bold', 13, 16, 12),
    ('Arial, 10 high', 'Regular', 9, 10, 8),
    ('MS Sans Serif 8 bold', 'Bold', 11, 13, 10),
    ('Arial bold, 20 high', 'Bold', 18, 20, 16),
]

out = ["/* Made by tools/mkfont.py from Liberation Sans (SIL Open Font License, licenses/). Don't edit. */", '',
       'typedef struct { signed char left; unsigned char width, advance; unsigned short at; } Glyph;',
       'typedef struct { int height, bold, italic; const Glyph *glyph; } Face;', '']
data, faces = [], []
for n, (name, style, em, height, base) in enumerate(FACES):
    font = ImageFont.truetype(os.path.join(sys.argv[1], f'LiberationSans-{style}.ttf'), em, layout_engine=ImageFont.Layout.BASIC)
    glyphs = []
    for c in range(32, 256):
        ch = bytes([c]).decode('cp1252', 'replace')
        if ch == '\ufffd':
            ch = '?'
        im = Image.new('1', (48, height))
        d = ImageDraw.Draw(im)
        d.fontmode = '1'
        d.text((12, base), ch, font=font, fill=1, anchor='ls')
        box = im.getbbox()
        left, right = (box[0], box[2]) if box else (12, 12)
        glyphs.append(f'{{{left - 12},{right - left},{round(font.getlength(ch))},{len(data)}}}')
        for y in range(height):
            bits = 0
            for x in range(left, right):
                bits |= (im.getpixel((x, y)) != 0) << (x - left)
            data.append(bits)
    out += [f'/* {name} */', f'static const Glyph glyphs{n}[224] = {{']
    out += ['    ' + ', '.join(glyphs[i:i + 8]) + ',' for i in range(0, 224, 8)] + ['};', '']
    faces.append(f'    {{{height}, {int(style == "Bold")}, {int(style == "Italic")}, glyphs{n}}},  /* {name} */')
out += ['static const Face faces[] = {'] + faces + ['};', '', "/* the letters' rows from the top, the leftmost pixel in the lowest bit */",
        f'static const unsigned int font_rows[{len(data)}] = {{']
out += ['    ' + ','.join(map(str, data[i:i + 32])) + ',' for i in range(0, len(data), 32)] + ['};']
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'sys', 'font_data.h'), 'w', newline='\n') as f:
    f.write('\n'.join(out) + '\n')
