#!/usr/bin/env python3
"""Odell Down Under decomp tool.

  odtool.py check            check the game files against the known SHA-1s
  odtool.py funcs            find every function in ODELL.EXE -> decomp/functions.txt
  odtool.py list [SEG:OFF]   annotated disassembly -> build/odell.lst (or one function to stdout)
  odtool.py res              extract the resources, images as PNG -> build/res/
  odtool.py reef             the nine screens joined into one picture -> build/reef.png
  odtool.py strings          the data segment's strings with their DS offsets

The game files are looked for in $ODELL_DIR, then gamefiles/ in the repository.
Needs Python 3 and capstone (pip install capstone) for funcs and list, Pillow for res.
"""
import hashlib
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from ne import NE, load_ordinals, load_symbols  # noqa: E402

GAME_FILES = {
    'ABOUMWIN.MID': '288e830a1893ee07b53ba6e0e92525397879f51d',
    'ATTRES.DLL': '4b4cf07a5bfc50e64e2d7054529df3d8e0626063',
    'CREAMWIN.MID': '8cfca7c98359680b8cb73e6582291f02d984da52',
    'DATARES.DLL': '7e51ec1fb2d7336f634f6c0738597e9f49488e7d',
    'DIB.DRV': '4dc2a4f419d4ed236ec7c91eb38760f0cb4be373',
    'EXPLMWIN.MID': 'ce1fae26fd66e860038112fe33eb01b7e592c217',
    'EXPL_WIN.MID': '9d068d9e3e263d98f51bf9f19bdbaa391389995c',
    'FISHRES.DLL': '56142514c77e235e474b69d49864237cff3e0956',
    'IMGRES.DLL': '522b46aa2dcc2a5b103ab342d0fd1404c115a4e3',
    'INFOMWIN.MID': '1d063d101b3506efbe2144a155b25442e825c2a0',
    'INFORES.DLL': 'e209f93cecd1c7bf139c9c2137346687a18230a1',
    'MAINMWIN.MID': 'bf09835d23990a55f8ee45a58e40038ba0c6751f',
    'ODELL.EXE': 'dba760b81c789a7ece7a58c1bf13c6b6262ad273',
    'PNTRES.DLL': '9f5e332539558ec45fcabec40ae3bdfe32ab8c5a',
    'REEFMWIN.MID': '00f21f2f4384466a4ec071e037101a0bfa9e5ade',
    'SELEMWIN.MID': '7a672ef8d0e9fbc6e0617323e6007268bac4092a',
    'SUCCMWIN.MID': '901fc3e184e7015c4300c9dfd5f16b4e4eee65b1',
    'TURNMWIN.MID': '1bdc82a91027e5c6fefa89c7de08d28aa9c4090f',
}
FUNCS = os.path.join(ROOT, 'decomp', 'functions.txt')
SYMS = os.path.join(ROOT, 'decomp', 'symbols.txt')
BUILD = os.path.join(ROOT, 'build')


def game_dir():
    for d in (os.environ.get('ODELL_DIR'), os.path.join(ROOT, 'gamefiles')):
        if d and os.path.isdir(d):
            return d
    sys.exit('game files not found: set ODELL_DIR or put them in gamefiles/')


def game_file(name):
    d = game_dir()
    for f in os.listdir(d):
        if f.upper() == name:
            return os.path.join(d, f)
    sys.exit(f'{name} not found in {d}')


def cmd_check(_):
    d = game_dir()
    present = {f.upper(): os.path.join(d, f) for f in os.listdir(d)}
    bad = 0
    for name, sha in GAME_FILES.items():
        if name not in present:
            print(f'{name:12} missing')
            bad += 1
            continue
        got = hashlib.sha1(open(present[name], 'rb').read()).hexdigest()
        print(f'{name:12} {"ok" if got == sha else "DIFFERENT " + got}')
        bad += got != sha
    sys.exit(1 if bad else 0)


def disasm():
    import capstone
    return capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)


# --- functions --------------------------------------------------------------------------

# reached only through jump tables or not at all: found by hand
EXTRA_FUNCS = []


def is_prologue(d, a):
    """The ways Borland C++ starts a function: a plain frame, or a Windows one (exported, _export
    or -W: mov ax,ds / nop / inc bp / push bp / mov bp,sp)."""
    return d[a:a + 3] == b'\x55\x8b\xec' or d[a:a + 7] == b'\x8c\xd8\x90\x45\x55\x8b\xec' or \
        d[a:a + 3] == b'\xc8'


def walk(md, data, start):
    """Every instruction address a function reaches, its near calls, and its switch tables."""
    todo, seen, calls, tables = [start], {}, set(), []
    while todo:
        a = todo.pop()
        while a not in seen and a < len(data):
            ins = next(md.disasm(data[a:a + 16], a, count=1), None)
            if ins is None:
                break
            seen[a] = ins.size
            m, op = ins.mnemonic, ins.op_str
            if m == 'call' and op.startswith('0x'):
                calls.add(int(op, 16))
            if m.startswith(('j', 'loop')) and op.startswith('0x'):
                todo.append(int(op, 16))
            t = re.match(r'word ptr cs:\[bx(?: \+ (0x[0-9a-f]+|\d+))?\]', op) if m == 'jmp' else None
            if t:
                # two kinds: 'jmp cs:[bx+table]' on a scaled index (table right after the
                # function), or a search of a value table (mov cx,n / mov bx,values) with the
                # addresses after the values
                disp = int(t.group(1), 0) if t.group(1) else 0
                back = data[max(0, a - 32):a]
                k = back.rfind(b'\xb9')
                v = re.search(rb'\xb9(..)\xbb(..)\x2e\x8b\x07', back, re.S)
                if v:
                    n, tab = struct.unpack('<HH', v.group(1) + v.group(2))
                    tables.append((tab, disp + 2 * n))
                    first = tab + disp
                else:
                    c = re.search(rb'(?:\x83\xfb(.)|\x81\xfb(..))[\x76\x77]', back, re.S)
                    n = (c.group(1)[0] if c.group(1) else struct.unpack('<H', c.group(2))[0]) + 1 if c else 0
                    first = disp
                    tables.append((first, 2 * n))
                for i in range(n):
                    todo.append(struct.unpack_from('<H', data, first + 2 * i)[0])
            if m in ('ret', 'retf', 'iret', 'jmp', 'ljmp'):
                break
            a += ins.size
    return seen, calls, tables


def analyse(ne):
    """{(seg, off): end}, plus the bytes no function accounts for"""
    md = disasm()
    code = [s.num for s in ne.segs if not s.is_data]
    starts = set(ne.entries.values()) | {(ne.entry[0], ne.entry[1])}
    for s in ne.segs:
        for o, (src, t) in s.relocs.items():
            if t[0] == 'int' and t[1] in code and t[2] != 0xffff:
                starts.add((t[1], t[2]))
    for e in EXTRA_FUNCS:
        a, b = e.split(':')
        starts.add((int(a), int(b, 16)))
    done, cover = {}, {c: bytearray(len(ne.segs[c - 1].data)) for c in code}
    work = list(starts)
    while True:
        while work:
            f = work.pop()
            data = ne.segs[f[0] - 1].data
            if f in done or f[0] not in code or f[1] >= len(data):
                continue
            seen, calls, tables = walk(md, data, f[1])
            done[f] = (seen, tables)
            for a, n in list(seen.items()) + tables:
                cover[f[0]][a:a + n] = b'\1' * n
            work += [(f[0], c) for c in calls]
        # code nothing refers to: a prologue in the bytes left over
        for c in code:
            data = ne.segs[c - 1].data
            for a in range(len(data) - 3):
                if not cover[c][a] and is_prologue(data, a) and (a == 0 or cover[c][a - 1] or data[a - 1] in (0, 0x90)):
                    work.append((c, a))
                    break
        if not work:
            break
    return done, cover


def find_functions(ne):
    return sorted(analyse(ne)[0])


def cmd_funcs(_):
    ne = NE(game_file('ODELL.EXE'))
    fs = find_functions(ne)
    with open(FUNCS, 'w') as f:
        f.write('# Every function of ODELL.EXE (seg:off), found by odtool.py funcs\n')
        for s, o in fs:
            f.write(f'{s}:{o:04x}\n')
    print(f'{len(fs)} functions -> {FUNCS}')
    for c, cov in analyse(ne)[1].items():
        d, a = ne.segs[c - 1].data, 0
        while a < len(cov):
            b = a
            while b < len(cov) and not cov[b]:
                b += 1
            if b - a > 1:
                print(f'  not reached: {c}:{a:04x}-{b:04x}  {d[a:min(b, a + 16)].hex()}')
            a = b + 1


def read_functions():
    out = []
    for line in open(FUNCS):
        line = line.split('#')[0].strip()
        if line:
            s, o = line.split(':')
            out.append((int(s), int(o, 16)))
    return out


# --- listing ----------------------------------------------------------------------------

def make_lister(ne):
    names = load_ordinals()
    sym = load_symbols(SYMS)
    ds = ne.segs[ne.autodata - 1].data

    def fname(sg, of):
        return sym.get((sg, of), f'sub_{sg}_{of:04x}')

    def dstr(a):
        if a < len(ds) and 32 <= ds[a] < 127:
            e = ds.find(b'\0', a)
            if 0 < e - a < 80 and all(32 <= c < 127 or c in (9, 10, 13) for c in ds[a:e]):
                return repr(ds[a:e].decode())
        return None

    md = disasm()

    def lines(sg, a, b):
        seg = ne.segs[sg - 1]
        for ins in md.disasm(seg.data[a:b], a):
            ann = []
            for k in range(ins.address, ins.address + ins.size):
                if k in seg.relocs:
                    _, t = seg.relocs[k]
                    if t[0] == 'ord':
                        ann.append(f'{t[1]}.{names.get((t[1], t[2]), t[2])}')
                    elif t[0] == 'name':
                        ann.append(f'{t[1]}.{t[2]}')
                    elif t[0] == 'int' and t[1] == ne.autodata:
                        ann.append(f'ds:{t[2]:04x}' if t[2] else 'DGROUP')
                    elif t[0] == 'int' and ins.mnemonic == 'lcall':
                        ann.append('-> ' + fname(t[1], t[2]))
                    elif t[0] == 'int':
                        ann.append('&' + fname(t[1], t[2]))
            op = ins.op_str
            if ins.mnemonic == 'call' and op.startswith('0x'):
                ann.append('-> ' + fname(sg, int(op, 16)))
            if 'push' in ins.mnemonic or 'mov' in ins.mnemonic:
                for m in re.finditer(r'\b0x([0-9a-f]{3,4})\b', op):
                    s = dstr(int(m.group(1), 16))
                    if s:
                        ann.append(s)
            yield f'{sg}:{ins.address:04x}  {ins.mnemonic:6} {op}' + ('   ; ' + ' '.join(ann) if ann else '')
    return fname, lines


def cmd_list(args):
    ne = NE(game_file('ODELL.EXE'))
    fs = read_functions()
    fname, lines = make_lister(ne)
    out = sys.stdout
    if not args:
        os.makedirs(BUILD, exist_ok=True)
        out = open(os.path.join(BUILD, 'odell.lst'), 'w')
    want = None
    if args:
        s, o = args[0].split(':')
        want = (int(s), int(o, 16))
    for sg in sorted({s for s, _ in fs}):
        offs = sorted(o for s, o in fs if s == sg) + [len(ne.segs[sg - 1].data)]
        for a, b in zip(offs, offs[1:]):
            if want and want != (sg, a):
                continue
            out.write(f'\n;================ {fname(sg, a)}  ({sg}:{a:04x}, {b - a} bytes)\n')
            for line in lines(sg, a, b):
                out.write(line + '\n')
    if not args:
        print(f'-> {out.name}')


# --- resources --------------------------------------------------------------------------

RES_NAMES = {32513: 'IMAGE', 32514: 'PALETTE', 32515: 'SOUND', 32516: 'TEXT', 15: 'NAMETABLE'}


def cmd_res(_):
    from images import read_frames, read_palette, to_png
    pal = next(read_palette(b) for t, _, b in NE(game_file('ODELL.EXE')).resources() if t == 32514)
    for name in ('ODELL.EXE', 'ATTRES.DLL', 'DATARES.DLL', 'FISHRES.DLL', 'IMGRES.DLL', 'INFORES.DLL', 'PNTRES.DLL'):
        out = os.path.join(BUILD, 'res', name.split('.')[0])
        os.makedirs(out, exist_ok=True)
        strings, count = [], 0
        for t, n, b in NE(game_file(name)).resources():
            t = RES_NAMES.get(t, t)
            count += 1
            base = os.path.join(out, f'{t}_{n}')
            if t == 'IMAGE':
                to_png(read_frames(b), pal, base + '.png')
            elif t == 'SOUND':
                open(base + '.wav', 'wb').write(b)
            elif t in ('DIALOG', 'MENU'):
                open(base + '.txt', 'w').write((dump_dialog if t == 'DIALOG' else dump_menu)(b))
            elif t == 'STRING':
                p = 0
                for k in range(16):
                    if b[p]:
                        strings.append(f'{(n - 1) * 16 + k}\t{b[p + 1:p + 1 + b[p]].decode("cp1252")!r}\n')
                    p += b[p] + 1
            else:
                open(base + '.bin', 'wb').write(b)
        if strings:
            open(os.path.join(out, 'strings.txt'), 'w').writelines(strings)
        print(f'{name}: {count} resources -> {out}')


def cmd_reef(_):
    from PIL import Image
    from images import read_frames, read_palette
    pal = next(read_palette(b) for t, _, b in NE(game_file('ODELL.EXE')).resources() if t == 32514)
    im = Image.new('P', (3 * 512, 3 * 320))
    im.putpalette([c for rgb in pal for c in rgb])
    for t, n, b in NE(game_file('IMGRES.DLL')).resources():
        if t == 32513 and 1100 <= n <= 1108:
            _, _, _, _, w, h, rows, _ = read_frames(b)[0]
            im.paste(Image.frombytes('P', (w, h), b''.join(rows)), ((n - 1100) % 3 * 512, (n - 1100) // 3 * 320))
    os.makedirs(BUILD, exist_ok=True)
    im.save(os.path.join(BUILD, 'reef.png'))
    print('-> ' + os.path.join(BUILD, 'reef.png'))


def _cstr(b, p):
    e = b.index(b'\0', p)
    return b[p:e].decode('latin-1'), e + 1


def _id_or_str(b, p):
    if b[p] == 0xff:
        return struct.unpack_from('<H', b, p + 1)[0], p + 3
    return _cstr(b, p)


def dump_dialog(b):
    style, n, x, y, w, h = struct.unpack_from('<IBHHHH', b, 0)
    p = 13
    menu, p = _id_or_str(b, p)
    cls, p = _id_or_str(b, p)
    cap, p = _cstr(b, p)
    out = [f'DIALOG {x},{y},{w},{h} style={style:#x} caption={cap!r}']
    if style & 0x40:
        pt = struct.unpack_from('<H', b, p)[0]
        face, p = _cstr(b, p + 2)
        out.append(f'FONT {pt} {face}')
    for _ in range(n):
        x, y, w, h, cid, st = struct.unpack_from('<HHHHHI', b, p)
        p += 14
        if b[p] & 0x80:
            klass = {0x80: 'BUTTON', 0x81: 'EDIT', 0x82: 'STATIC', 0x83: 'LISTBOX', 0x84: 'SCROLLBAR',
                     0x85: 'COMBOBOX'}.get(b[p], hex(b[p]))
            p += 1
        else:
            klass, p = _cstr(b, p)
        text, p = _id_or_str(b, p)
        extra = b[p]
        p += 1 + extra
        out.append(f'  {klass:8} id={cid:<5} {x},{y},{w},{h} style={st:#x} {text!r}')
    return '\n'.join(out) + '\n'


def dump_menu(b):
    out = []

    def items(p, depth):
        while True:
            fl = struct.unpack_from('<H', b, p)[0]
            p += 2
            if fl & 0x10:
                text, p = _cstr(b, p)
                out.append('  ' * depth + f'POPUP {text!r}')
                p = items(p, depth + 1)
            else:
                mid = struct.unpack_from('<H', b, p)[0]
                text, p = _cstr(b, p + 2)
                out.append('  ' * depth + (f'ITEM {mid} {text!r}' if text or mid else 'SEPARATOR')
                           + (f' flags={fl & ~0x80:#x}' if fl & ~0x80 else ''))
            if fl & 0x80:
                return p
    items(4, 0)
    return '\n'.join(out) + '\n'


def cmd_strings(_):
    ne = NE(game_file('ODELL.EXE'))
    ds = ne.segs[ne.autodata - 1].data
    for m in re.finditer(rb'[\x20-\x7e\t\r\n]{4,}\0', ds):
        print(f'{m.start():04x}  {m.group()[:-1].decode()!r}')


def main():
    cmds = {'check': cmd_check, 'funcs': cmd_funcs, 'list': cmd_list, 'res': cmd_res, 'reef': cmd_reef,
            'strings': cmd_strings}
    if len(sys.argv) < 2 or sys.argv[1] not in cmds:
        sys.exit(__doc__)
    cmds[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    main()
