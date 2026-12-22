"""The game's IMAGE resources (IMGRES.DLL, FISHRES.DLL) and its palette.

An IMAGE holds one or more 8-bit frames:

  u16 frames, u16 frames (again)
  per frame, 24 bytes:
    00 u16 height, 02 u16 width      the whole cell
    04 u16 stride                    bytes from one stored row to the next
    06 i16 -1
    08 u16 x, 0A u16 y               where the stored pixels go in the cell
    0C u32 0
    10 u16 w, 12 u16 h               the stored pixels' size
    14 u32 offset                    of the first row, from the start of the resource
  per row, stride bytes:
    u16 first, u16 end               the columns that are not transparent
    w pixels                         colour 0 is transparent

The PALETTE resource (type 32514, id 133, in ODELL.EXE) is a RIFF PAL file.
"""
import struct


def read_palette(b):
    p = b.index(b'data') + 8
    n = struct.unpack_from('<H', b, p + 2)[0]
    return [tuple(b[p + 4 + 4 * i:p + 7 + 4 * i]) for i in range(n)]


def read_frames(b):
    """[(cell width, cell height, x, y, w, h, [row bytes], [(first, end)])]"""
    n = struct.unpack_from('<H', b, 0)[0]
    out = []
    for i in range(n):
        ch, cw, stride, _, x, y, _, w, h, off = struct.unpack_from('<HHHhHHIHHI', b, 4 + 24 * i)
        rows, ext = [], []
        for r in range(h):
            p = off + r * stride
            ext.append(struct.unpack_from('<HH', b, p))
            rows.append(b[p + 4:p + 4 + w].ljust(w, b'\0'))
        out.append((cw, ch, x, y, w, h, rows, ext))
    return out


def to_png(frames, pal, path):
    """All the frames side by side in one PNG, colour 0 clear."""
    from PIL import Image
    im = Image.new('P', (sum(max(f[0], f[2] + f[4]) for f in frames), max(max(f[1], f[3] + f[5]) for f in frames)), 0)
    im.putpalette([c for rgb in pal for c in rgb])
    x0 = 0
    for cw, _, x, y, w, h, rows, _ in frames:
        im.paste(Image.frombytes('P', (w, h), b''.join(rows)), (x0 + x, y))
        x0 += max(cw, x + w)
    im.save(path, transparency=0)
