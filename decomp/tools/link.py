"""Build ODELL.EXE from decomp/match with Borland C++ 3.1 (in DOSBox) and compare it with the original.

    BC31_DIR=... python decomp/tools/link.py [-k DIR]

-k keeps everything that was built (objects, map, EXE) in DIR. The resources (dialogs, menus, icons, sounds) are not in
this repository: they are taken from your own ODELL.EXE. As in the original, the program is linked with debug
information, RLINK adds the resources and TDSTRIP takes the debug information away again.
"""
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from match import FLAGS, MATCH, order  # noqa: E402
from odtool import NE, game_file       # noqa: E402

TLINK = os.environ.get('TLINK_FLAGS', '/Twe /c /s /v')
NAMES = {0xff01: b'IMAGE', 0xff02: b'PALETTE', 0xff03: b'SOUND', 0xff04: b'TEXT'}       # what the name table says


def resources():
    """the resources of the original as a .RES file"""
    d = open(game_file('ODELL.EXE'), 'rb').read()

    def w(i):
        return int.from_bytes(d[i:i + 2], 'little')
    ne = w(0x3c)
    i = ne + w(ne + 0x24)
    shift, i, out = w(i), i + 2, []
    while w(i):
        kind, count = w(i), w(i + 2)
        i += 8
        for _ in range(count):
            at, size, flags, ident = w(i) << shift, w(i + 2) << shift, w(i + 4), w(i + 6)
            i += 12
            if kind != 0x800f:                          # the name table: RLINK writes it
                name = NAMES[kind] + b'\0' if kind in NAMES else b'\xff' + (kind & 0x7fff).to_bytes(2, 'little')
                out.append(name + b'\xff' + (ident & 0x7fff).to_bytes(2, 'little') + flags.to_bytes(2, 'little')
                           + size.to_bytes(4, 'little') + d[at:at + size])
    return b''.join(out)


def build(tmp):
    bc = os.environ.get('BC31_DIR') or sys.exit('set BC31_DIR to the Borland C++ 3.1 folder')
    src = sorted((f for f in os.listdir(MATCH) if f.upper().endswith(('.C', '.ASM'))), key=order)
    for f in os.listdir(MATCH):
        data = open(os.path.join(MATCH, f), 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')
        open(os.path.join(tmp, f.upper()), 'wb').write(data)
    open(os.path.join(tmp, 'ODELL.RES'), 'wb').write(resources())
    bat = []
    for f in src:
        b = f.split('.')[0].upper()
        bat.append(f'C:\\BIN\\BCC.EXE {FLAGS} -IC:\\INCLUDE;D:\\ {b}.C > {b}.TXT' if f.upper().endswith('.C') else
                   f'C:\\BIN\\TASM.EXE /ml {b}.ASM > {b}.TXT')
    objs = [f.split('.')[0].upper() + '.OBJ' for f in src]
    lines = ['C:\\LIB\\C0WL.OBJ'] + objs
    rsp = ' +\r\n'.join(lines) + '\r\nODELL.EXE\r\nODELL.MAP\r\nC:\\LIB\\IMPORT.LIB C:\\LIB\\MATHWL.LIB C:\\LIB\\CWL.LIB\r\nODELL.DEF\r\n'
    open(os.path.join(tmp, 'LINK.RSP'), 'w', newline='').write(rsp)
    bat.append(f'C:\\BIN\\TLINK.EXE {TLINK} @LINK.RSP > LINK.TXT')
    bat.append('C:\\BIN\\RLINK.EXE -t -31 ODELL.RES ODELL.EXE > RLINK.TXT')
    bat.append('C:\\BIN\\TDSTRIP.EXE ODELL.EXE > STRIP.TXT')
    open(os.path.join(tmp, 'GO.BAT'), 'w', newline='').write('\r\n'.join(bat) + '\r\n')
    conf = os.path.join(tmp, 'db.conf')
    open(conf, 'w').write(f'[dosbox]\nmemsize=32\n[cpu]\ncore=dynamic\ncycles=max\n[mixer]\nnosound=true\n[autoexec]\n'
                          f'mount c "{os.path.abspath(bc)}"\nmount d "{tmp}"\nset PATH=C:\\BIN\nd:\ncall GO.BAT\nexit\n')
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    subprocess.run(['dosbox', '-conf', conf, '-noconsole'], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    for f in sorted(os.listdir(tmp)):
        if f.endswith('.TXT'):
            for line in open(os.path.join(tmp, f), encoding='latin-1'):
                if re.search(r'Error|Fatal|Undefined', line) and 'messages:' not in line:
                    print(f, line.strip())
    return os.path.join(tmp, 'ODELL.EXE')


def compare(exe):
    a, b = NE(exe), NE(game_file('ODELL.EXE'))
    print(f'{len(a.segs)} segments, the original has {len(b.segs)}')
    good = len(a.segs) == len(b.segs)
    for i, (x, y) in enumerate(zip(a.segs, b.segs), 1):
        bad = [k for k in range(min(len(x.data), len(y.data))) if x.data[k] != y.data[k]]
        rel = {k: v for k, v in x.relocs.items()} == {k: v for k, v in y.relocs.items()}
        ok = not bad and len(x.data) == len(y.data) and rel and x.flags == y.flags
        good &= ok
        print(f'segment {i:2}: ' + ('identical' if ok else f'{len(x.data)} bytes, original {len(y.data)}, {len(bad)} differ'
              + (f' from {bad[0]:04x}' if bad else '') + ('' if rel else ', relocations differ') + f', flags {x.flags:x} {y.flags:x}'))
    x, y = open(exe, 'rb').read(), open(game_file('ODELL.EXE'), 'rb').read()
    for n, d in (('built', x), ('original', y)):
        print(f'{n:9}{len(d)} bytes, SHA-256 {hashlib.sha256(d).hexdigest()}')
    bad = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
    print('The whole file is identical.' if x == y else
          f'The files differ: {len(bad)} bytes' + (f', the first at {bad[0]:x}' if bad else ''))
    return x == y


def main():
    keep = sys.argv[sys.argv.index('-k') + 1] if '-k' in sys.argv else None
    tmp = keep or tempfile.mkdtemp(prefix='odlink')
    os.makedirs(tmp, exist_ok=True)
    try:
        exe = build(os.path.abspath(tmp))
        if not os.path.exists(exe):
            sys.exit('no EXE:\n' + open(os.path.join(tmp, 'LINK.TXT'), encoding='latin-1').read()[-1500:])
        sys.exit(0 if compare(exe) else 1)
    finally:
        if not keep:
            shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
