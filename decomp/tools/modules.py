"""The source files of the original, as far as the calls give them away.

    python decomp/tools/modules.py

TLINK turned far calls into near ones (nop / push cs / call) only when the function was in the same object file, and
the compiler wrote push cs / call itself for functions further up in the file. A far call that stayed one although it
stays inside its segment therefore goes to another file, and so does a shortened one that goes backwards. A file starts at
an even address, and a zero byte after a function fills up to one. This prints the fewest files per segment that agree with that.
"""
import os
import sys
from bisect import bisect_right

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from odtool import *            # noqa


def modules():
    """{segment: [offset of the first function of each file]}"""
    ne = NE(game_file('ODELL.EXE'))
    md = disasm()
    fs = sorted(read_functions())
    out = {}
    for sg in range(2, 12):
        offs = [o for s, o in fs if s == sg]
        seg = ne.segs[sg - 1]
        cuts, far, pads = {o for o in offs[1:] if not o & 1}, set(), set()
        for f, e in zip(offs, offs[1:] + [len(seg.data)]):
            for i in md.disasm(seg.data[f:e], f):
                b = i.bytes
                if b[0] == 0xe8 and i.address and seg.data[i.address - 1] == 0x0e:
                    t = (i.address + 3 + int.from_bytes(b[1:3], 'little')) & 0xffff
                    if t in offs and seg.data[i.address - 2] == 0x90 and t < f:
                        far.add((f, t))                 # further up, yet not known to the compiler: another file
                    elif t in offs:
                        lo, hi = sorted((f, t))
                        cuts -= {c for c in cuts if lo < c <= hi}
                elif b[0] == 0x9a:
                    r = seg.relocs.get(i.address + 1)
                    if r and r[1][0] == 'int' and r[1][1] == sg:
                        far.add((f, r[1][2]))
                if i.mnemonic.startswith('ret'):
                    if e - i.address - i.size == 1:
                        pads.add(e)             # a byte to get to an even address: the end of a file
                    break
        starts = [offs[0]]
        for g in offs[1:]:
            if g in pads:
                starts.append(g)
                continue
            here = [o for o in offs if starts[-1] <= o < g]
            if any((a, g) in far or (g, a) in far for a in here):
                last = max(a for a in here if (a, g) in far or (g, a) in far)
                ok = [c for c in cuts if last < c <= g]
                if ok:
                    starts.append(max(ok))
                else:
                    print(f'{sg}:{g:04x} cannot be separated from {last:04x}', file=sys.stderr)
        out[sg] = starts
    return out


if __name__ == '__main__':
    for sg, st in modules().items():
        print(f'{sg}: ' + ' '.join(f'{o:04x}' for o in st))
