"""Makes src/sys/font_data.h (and src/sys/font_outline.h, below): Liberation Sans drawn at the sizes the game's Windows 3.1 fonts had.

    python tools/mkfont.py /usr/share/fonts/truetype/liberation

Liberation Sans is as wide as Arial, letter for letter, and MS Sans Serif is close to it. The letters are drawn by
its own hinting, without smoothing, as Windows 3.1 drew them. The small bold face is the plain one drawn twice, one
pixel apart, which is how Windows 3.1 made it.

font_outline.h has the outlines of the same letters, for smooth text (smooth.c). It needs fontTools.
"""
import io
import os
import sys

# all of the hinting: FreeType's default leaves out the sideways part, and the stems and gaps come out uneven
os.environ['FREETYPE_PROPERTIES'] = 'truetype:interpreter-version=35'

from PIL import Image, ImageDraw, ImageFont

FACES = [  # name, file, pixels per em, cell height, baseline from the top of the cell
    ('MS Sans Serif 8', 'Regular', 11, 13, 10),
    ('MS Sans Serif 8 italic', 'Italic', 11, 13, 10),
    ('System', 'Bold', 13, 16, 12),
    ('Arial, 10 high', 'Regular', 9, 10, 8),
    ('MS Sans Serif 8 bold', 'Twice', 11, 13, 10),
    ('Arial bold, 20 high', 'Bold', 18, 20, 16),
]

OUTLINES = ['Regular', 'Bold', 'Italic']

out = ["/* Made by tools/mkfont.py from Liberation Sans (SIL Open Font License, licenses/). Don't edit. */", '',
       'typedef struct { signed char left; unsigned char width, advance; unsigned short at; } Glyph;',
       'typedef struct { int height, bold, italic; const Glyph *glyph; int em, base, outline; } Face;', '']
data, faces = [], []


def twice(im, ch):
    """the picture of a letter made bold; an m or a w gets a wider gap first, or it would fill up"""
    box = im.getbbox()
    if box and ch in 'mw':
        wide = Image.new('1', im.size)
        x2 = box[0]
        columns = [[im.getpixel((x, y)) for y in range(im.height)] for x in range(box[0], box[2])]
        low = [sum(1 for v in c if v) for c in columns]
        for x, c in enumerate(columns):
            for y, v in enumerate(c):
                wide.putpixel((x2, y), v)
            x2 += 1
            if ch == 'm' and 0 < x < len(columns) - 1 and low[x] == min(low):
                for y, v in enumerate(c):       # a gap of one, made two
                    wide.putpixel((x2, y), v)
                x2 += 1
        im = wide
    grown = im.getbbox()[2] - box[2] if box else 0
    out = im.copy()
    out.paste(255, (1, 0), im.crop((0, 0, im.width - 1, im.height)))
    return out, grown + 1


for n, (name, style, em, height, base) in enumerate(FACES):
    font = ImageFont.truetype(os.path.join(sys.argv[1], f'LiberationSans-{"Regular" if style == "Twice" else style}.ttf'), em, layout_engine=ImageFont.Layout.BASIC)
    glyphs = []
    for c in range(32, 256):
        ch = bytes([c]).decode('cp1252', 'replace')
        if ch == '\ufffd':
            ch = '?'
        im = Image.new('1', (48, height))
        d = ImageDraw.Draw(im)
        d.fontmode = '1'
        d.text((12, base), ch, font=font, fill=1, anchor='ls')
        more = 0
        if style == 'Twice':
            im, more = twice(im, ch)
        box = im.getbbox()
        left, right = (box[0], box[2]) if box else (12, 12)
        advance = round(font.getlength(ch)) + more
        if ch.isalnum() and height == 13 and style != 'Italic':
            advance = max(advance, right - 12 + 1)      # small letters do not touch
        glyphs.append(f'{{{left - 12},{right - left},{advance},{len(data)}}}')
        for y in range(height):
            bits = 0
            for x in range(left, right):
                bits |= (im.getpixel((x, y)) != 0) << (x - left)
            data.append(bits)
    out += [f'/* {name} */', f'static const Glyph glyphs{n}[224] = {{']
    out += ['    ' + ', '.join(glyphs[i:i + 8]) + ',' for i in range(0, 224, 8)] + ['};', '']
    faces.append(f'    {{{height}, {int(style in ("Bold", "Twice"))}, {int(style == "Italic")}, glyphs{n}, {em}, {base}, {OUTLINES.index("Regular" if style == "Twice" else style)}}},  /* {name} */')
out += ['static const Face faces[] = {'] + faces + ['};', '', "/* the letters' rows from the top, the leftmost pixel in the lowest bit */",
        f'static const unsigned int font_rows[{len(data)}] = {{']
out += ['    ' + ','.join(map(str, data[i:i + 32])) + ',' for i in range(0, len(data), 32)] + ['};']
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'sys', 'font_data.h'), 'w', newline='\n') as f:
    f.write('\n'.join(out) + '\n')


def outline(style):
    """the font with the letters of Windows' code page alone, without hinting, names and kerning"""
    from fontTools import subset
    options = subset.Options()
    options.hinting = False
    options.layout_features = []
    options.name_IDs = []
    options.notdef_outline = True
    options.drop_tables += ['GDEF', 'GPOS', 'GSUB', 'kern', 'DSIG', 'post', 'OS/2', 'name', 'gasp']
    font = subset.load_font(os.path.join(sys.argv[1], f'LiberationSans-{style}.ttf'), options)
    s = subset.Subsetter(options)
    s.populate(unicodes=[ord(ch) for c in range(32, 256) for ch in bytes([c]).decode('cp1252', 'ignore')])
    s.subset(font)
    font.recalcTimestamp = False
    name = io.BytesIO()
    font.save(name)
    return name.getvalue()


out = ["/* Made by tools/mkfont.py: the outlines of Liberation Sans' letters (SIL Open Font License, licenses/). */", '']
for style in OUTLINES:
    d = outline(style)
    out += [f'static const unsigned char outline_{style.lower()}[{len(d)}] = {{']
    out += [','.join(map(str, d[i:i + 32])) + ',' for i in range(0, len(d), 32)] + ['};', '']
out += ['static const unsigned char *const outlines[] = {' + ', '.join('outline_' + s.lower() for s in OUTLINES) + '};']
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'sys', 'font_outline.h'), 'w', newline='\n') as f:
    f.write('\n'.join(out) + '\n')
