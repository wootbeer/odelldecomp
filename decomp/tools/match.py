#!/usr/bin/env python3
"""Compile the matching C with Borland C++ 3.1 and compare it with ODELL.EXE.

  match.py cmp FILE.C... [-v]    compile and compare; a function that differs is shown (-v: whole)
  match.py all                   every file in decomp/match, and write decomp/match/STATUS.md
  match.py raw FILE.C            just the compiler's code for a file, disassembled

BC31_DIR is the folder with Borland C++ 3.1's BIN, INCLUDE and LIB. Needs dosbox and capstone.

A function is compared when the line before it is a comment with its address: /* 6:2440 */
Every byte has to be the same. Where the compiler left an address to the linker, the address
itself is checked: calls by the callee's name (its own address comment, or decomp/symbols.txt, or
sub_SEG_OFF), globals by the address in decomp/match/ODELL.H (or in the name, g_XXXX). What can't be checked is
counted and reported ("unchecked").
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from ne import NE, load_ordinals, load_symbols  # noqa: E402
from odtool import ROOT, SYMS, disasm, game_file, read_functions  # noqa: E402
from omf import Obj  # noqa: E402

MATCH = os.path.join(ROOT, 'decomp', 'match')
FLAGS = os.environ.get('BCC_FLAGS', '-c -ml -3 -W -Z -d -r- -v')
RTL = {'F_SCOPY@': (1, 0x22c), 'F_SPUSH@': (1, 0x326)}


def compile_files(paths, flags=FLAGS):
    """{path: (Obj or None, compiler output)}, all in one DOSBox run"""
    bc = os.environ.get('BC31_DIR') or sys.exit('set BC31_DIR to the Borland C++ 3.1 folder')
    tmp = tempfile.mkdtemp(prefix='odbcc')
    try:
        for h in os.listdir(MATCH):
            if h.upper().endswith('.H'):
                shutil.copy(os.path.join(MATCH, h), os.path.join(tmp, h.upper()))
        bat = []
        for i, p in enumerate(paths):
            shutil.copy(p, os.path.join(tmp, f'F{i}' + os.path.splitext(p)[1].upper()))
            bat.append(f'C:\\BIN\\BCC.EXE {flags} -IC:\\INCLUDE;D:\\ F{i}.C > F{i}.TXT' if p.upper().endswith('.C') else
                       f'C:\\BIN\\TASM.EXE /ml F{i}.ASM > F{i}.TXT')
        open(os.path.join(tmp, 'GO.BAT'), 'w').write('\r\n'.join(bat) + '\r\n')
        conf = os.path.join(tmp, 'db.conf')
        open(conf, 'w').write(f'[dosbox]\nmemsize=32\n[cpu]\ncore=dynamic\ncycles=max\n[mixer]\nnosound=true\n[autoexec]\n'
                              f'mount c "{os.path.abspath(bc)}"\nmount d "{tmp}"\nset PATH=C:\\BIN\nd:\ncall GO.BAT\nexit\n')
        env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
        subprocess.run(['dosbox', '-conf', conf, '-noconsole'], env=env, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL, timeout=60 + 20 * len(paths))
        out = {}
        for i, p in enumerate(paths):
            txt = os.path.join(tmp, f'F{i}.TXT')
            obj = os.path.join(tmp, f'F{i}.OBJ')
            log = open(txt, encoding='latin-1').read() if os.path.exists(txt) else 'the compiler did not run'
            out[p] = (Obj(obj) if os.path.exists(obj) else None, log)
        return out
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def addresses(path):
    """[(name, seg, off)] from the address comments"""
    out, want = [], None
    for line in open(path):
        m = re.match(r'/\* (\d+):([0-9a-fA-F]{4}) \*/', line)
        if m:
            want = (int(m.group(1)), int(m.group(2), 16))
            continue
        m = re.match(r'; (\d+):([0-9a-f]{4})$', line)       # BLIT.ASM
        if m:
            want = (int(m.group(1)), int(m.group(2), 16))
        elif want and re.match(r'_\w+ proc', line):
            out.append((line.split()[0][1:], *want))
            want = None
        elif want and line.strip():
            m = re.search(r'(\w+)\s*\(', line)
            if m:
                out.append((m.group(1), *want))
            want = None
    return out


class Checker:
    def __init__(self, files):
        self.ne = NE(game_file('ODELL.EXE'))
        fs = read_functions()
        self.end = {}
        for sg in {s for s, _ in fs}:
            offs = sorted(o for s, o in fs if s == sg) + [len(self.ne.segs[sg - 1].data)]
            self.end.update({(sg, a): b for a, b in zip(offs, offs[1:])})
        self.funcs = {n: a for a, n in load_symbols(SYMS).items()}
        for p in files:
            self.funcs.update({n: (s, o) for n, s, o in addresses(p)})
        from ctypes16 import Types
        ty = Types()                    # the addresses of the globals are in the header
        ty.load(open(os.path.join(MATCH, 'ODELL.H')).read())
        self.globals = {n: o for n, (o, _) in ty.vars.items()}
        self.upper = {n.upper(): a for n, a in self.funcs.items()}
        self.api = {n.upper(): (m, o) for (m, o), n in load_ordinals().items()}

    def func(self, name):
        n = name[1:] if name.startswith('_') else name
        m = re.fullmatch(r'sub_(\d+)_([0-9a-f]{4})', n.lower())
        return self.funcs.get(n) or RTL.get(name) or (self.upper.get(n) if n.isupper() else None) or ((int(m.group(1)), int(m.group(2), 16)) if m else None)

    def glob(self, name):
        n = name[1:] if name.startswith('_') else name
        m = re.fullmatch(r'g_([0-9a-f]{4})', n)
        return self.globals.get(n, int(m.group(1), 16) if m else None)

    def compare(self, obj, name, seg, off):
        """(ok, message, built bytes, original bytes, set of differing offsets)"""
        pub = obj.pubs.get('_' + name) or obj.pubs.get(name.upper()) or obj.pubs.get(name)
        if not pub:
            return False, 'not in the object file', b'', b'', set()
        sname, start = pub
        code = obj.segs[sname]
        stop = min([o for s, o in obj.pubs.values() if s == sname and o > start] + [len(code)])
        mine = bytearray(code[start:stop])
        s = self.ne.segs[seg - 1]
        orig = s.data[off:self.end[(seg, off)]]
        if len(orig) == len(mine) + 1 and orig[-1] == 0 and (off + len(orig)) % 2 == 0:
            orig = orig[:-1]                    # the last function of a file: a byte to fill up
        fix = {o - start: f for o, f in obj.fixups[sname].items() if start <= o < stop}
        bad, unchecked, wrong, len0 = set(), [], [], len(mine)
        exact = bytes(mine)
        for i in range(max(len(mine), len(orig))):
            if i >= len(mine) or i >= len(orig) or mine[i] != orig[i]:
                bad.add(i)
        # a near call back to a function of this file, which has moved while others do not match yet
        for i in range(2, min(len(mine), len(orig)) - 2):
            if exact[i - 1:i + 1] == b'\x0e\xe8' == orig[i - 1:i + 1] and not {i + 1, i + 2} & set(fix):
                at = start + i + 3 + int.from_bytes(exact[i + 1:i + 3], 'little', signed=True)
                to = (off + i + 3 + int.from_bytes(orig[i + 1:i + 3], 'little', signed=True)) & 0xffff
                callee = next((n for n, x in obj.pubs.items() if x == (sname, at)), None)
                if callee and self.func(callee) == (seg, to):
                    bad -= {i + 1, i + 2}
        for o, (loc, _, (kind, tname), disp) in fix.items():
            size = {1: 2, 2: 2, 3: 4, 5: 2}.get(loc, 2)
            where = set(range(o, o + size))
            inline = int.from_bytes(exact[o:o + 2], 'little')
            rel = s.relocs.get(off + o)
            if loc == 3 or (loc == 1 and kind == 'ext' and exact[o - 1] == 0xe8):        # a call
                if kind == 'seg' and tname == sname:                # a function further down this file
                    at = disp + (inline if loc == 3 else 0)
                    tname = next((n for n, x in obj.pubs.items() if x == (sname, at)), tname)
                    kind = 'ext' if tname != sname else kind
                want = self.func(tname) if kind == 'ext' else None
                api = self.api.get(tname) if kind == 'ext' else None
                ok = None
                if exact[o - 1] == 0x9a and orig[o - 1:o + 2] == b'\x90\x0e\xe8':         # shortened by TLINK
                    t = (off + o + 4 + int.from_bytes(orig[o + 2:o + 4], 'little')) & 0xffff
                    ok = want == (seg, t) if want else None
                    where |= {o - 1}
                elif rel:
                    t = rel[1]
                    if t[0] == 'int':
                        ok = want == (t[1], t[2]) if want else None
                    elif t[0] == 'ord':
                        ok = api == (t[1], t[2]) if api else None
                else:
                    ok = False
            elif rel and rel[1][0] == 'int':                    # a segment, or a function's offset
                t = rel[1]
                if kind == 'ext' and self.func(tname):
                    ok = self.func(tname)[0] == t[1] if loc == 2 else self.func(tname) == (t[1], t[2])
                elif kind == 'seg' and tname.endswith('_TEXT'):
                    ok = None
                else:
                    ok = t[1] == self.ne.autodata
            elif kind == 'ext':                                 # a global's offset
                g = self.glob(tname)
                if g is not None and len(mine) != len(orig):
                    mine[o:o + 2] = ((g + inline + disp) & 0xffff).to_bytes(2, 'little')
                ok = None if g is None else (g + inline + disp) & 0xffff == int.from_bytes(orig[o:o + 2], 'little')
            elif kind == 'seg' and tname.endswith('_TEXT'):     # a switch table
                ok = (inline + disp - start + off) & 0xffff == int.from_bytes(orig[o:o + 2], 'little')
            elif kind in ('seg', 'grp') and loc in (1, 5):      # a string or a static
                q = int.from_bytes(orig[o:o + 2], 'little')
                data = obj.segs.get(tname if kind == 'seg' else '_DATA', b'')
                a = inline + disp
                e = data.find(b'\0', a)
                dseg = self.ne.segs[self.ne.autodata - 1].data
                dfix, drel = obj.fixups.get('_DATA', {}), self.ne.segs[self.ne.autodata - 1].relocs
                if tname in ('_DATA', 'DGROUP') and a in dfix:  # an array of pointers to strings
                    ok, k = True, 0
                    while a + k in dfix and q + k in drel and drel[q + k][1][0] == 'int':
                        x, y = int.from_bytes(data[a + k:a + k + 2], 'little') + dfix[a + k][3], drel[q + k][1][2]
                        ok = ok and data[x:data.find(b'\0', x) + 1] == dseg[y:dseg.find(b'\0', y) + 1]
                        k += 4
                    ok = ok and k > 0
                else:
                    ok = bytes(data[a:e + 1]) == dseg[q:q + e + 1 - a] if tname in ('_DATA', 'DGROUP') and e >= 0 else None
            else:
                ok = None
            if ok is None:
                unchecked.append(tname)
            if ok is False:
                wrong.append(tname)
            bad = bad - where if ok or ok is None else bad | where
            if ok and len(mine) == len0:                        # show what is right as it is in the original
                for q in where:
                    if q < len(mine) and q < len(orig):
                        mine[q] = orig[q]
        msg = f'{len(orig)} bytes' + (f', unchecked: {" ".join(sorted(set(unchecked)))}' if unchecked else '')
        if bad and len(bad) < 12:
            msg += ', at ' + ' '.join(f'{off + b:04x}' for b in sorted(bad))
        if wrong and len(mine) == len(orig):
            msg += f', wrong: {" ".join(sorted(set(wrong)))}'
        return not bad, msg, bytes(mine), orig, bad


def show(mine, orig, off, whole):
    md = disasm()
    a = [(i.address, i.mnemonic + ' ' + i.op_str) for i in md.disasm(mine, off)]
    b = [(i.address, i.mnemonic + ' ' + i.op_str) for i in md.disasm(orig, off)]
    import difflib

    def norm(t):
        t = re.sub(r'^(lcall) .*', r'\1', t)
        return re.sub(r'^(j\w+|loop|call) 0x.*', r'\1', t)
    sm = difflib.SequenceMatcher(None, [norm(t) for _, t in a], [norm(t) for _, t in b], False)
    for op, i, j, k, m in sm.get_opcodes():
        if op == 'equal' and not whole:
            continue
        for x in range(max(j - i, m - k)):
            l = f'{a[i + x][0]:04x} {a[i + x][1]}' if i + x < j else ''
            r = f'{b[k + x][0]:04x} {b[k + x][1]}' if k + x < m else ''
            print(f'  {"=" if op == "equal" else "|"} {l:46.46}  {r}')


def order(name):
    m = re.match(r'SEG(\d+)(.*)', name)
    return (int(m.group(1)), m.group(2)) if m else (5, 'Z')


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('cmp', 'all', 'raw'):
        sys.exit(__doc__)
    files = [a for a in sys.argv[2:] if not a.startswith('-')]
    if sys.argv[1] == 'all':
        files = [os.path.join(MATCH, f) for f in sorted(os.listdir(MATCH), key=order) if f.upper().endswith(('.C', '.ASM'))]
    built = compile_files(files)
    if sys.argv[1] == 'raw':
        for p, (obj, log) in built.items():
            print(log)
            for n, b in (obj.segs if obj else {}).items():
                if n.endswith('_TEXT'):
                    for i in disasm().disasm(bytes(b), 0):
                        print(f'{i.address:04x}  {i.mnemonic} {i.op_str}')
        return
    ck = Checker([os.path.join(MATCH, f) for f in os.listdir(MATCH) if f.upper().endswith(('.C', '.ASM'))] + files)
    good = total = size = 0
    rows = []
    for p, (obj, log) in built.items():
        log = '\n'.join(l for l in log.split('\n') if re.search(r'Error|Fatal' + ('|Warning' if '-v' in sys.argv else ''), l) and 'messages:' not in l)
        if log:
            print(log)
        res = []
        for n, s, o in addresses(p):
            total += 1
            ok, msg, mine, orig, bad = ck.compare(obj, n, s, o) if obj else (False, 'did not compile', b'', b'', set())
            res.append((n, ok))
            if ok:
                good += 1
                size += len(orig)
            if not ok or 'unchecked' in msg:
                print(f'{"ok      " if ok else "DIFFERS "} {s}:{o:04x} {n}: {msg}' + ('' if ok else f', {len(bad)} differ'))
            if not ok and sys.argv[1] == 'cmp' and orig:
                show(mine, orig, o, '-v' in sys.argv)
        rows.append(f'| {os.path.basename(p)} | {sum(ok for _, ok in res)} of {len(res)} | '
                    + ', '.join(n if ok else n + ' (differs)' for n, ok in res) + ' |')
    print(f'{good} of {total} functions match, {size} bytes')
    if sys.argv[1] == 'all':
        game = [(s, o) for s, o in read_functions() if s > 1]
        gsize = sum(len(s.data) for s in ck.ne.segs[1:11])
        with open(os.path.join(MATCH, 'STATUS.md'), 'w') as f:
            f.write('Matching status\n===============\n\nWritten by `python decomp/tools/match.py all`. A function '
                    'counts when every byte of it matches\nODELL.EXE. `link.py` compares the whole file.\n\n'
                    f'**{good} of {len(game)} functions match, {size} of {gsize} bytes ({100 * size / gsize:.1f}%).** The rest fills up to even addresses. '
                    f"Borland's run-time (segment 1)\nis not counted.\n\n| File | Matching | Functions |\n|---|---|---|\n"
                    + '\n'.join(rows) + '\n')


if __name__ == '__main__':
    main()
