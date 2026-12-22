#!/usr/bin/env python3
"""Draft C for a function of ODELL.EXE, from Borland's unoptimised code.

  draft.py SEG:OFF...     the functions as C, to stdout
  draft.py SEG            every function of a segment
  draft.py infer          what the code says about globals and functions ODELL.H doesn't have yet,
                          as declarations to start from

The code is compiled with -Z only, so each statement is still a run of instructions of its own and the
control flow is in the order it was written. The draft is made to be compiled and compared (match.py)
and then tidied by hand: what the tool could not work out is marked with '??'.

Types come from WINDOWS.H (BC31_DIR) and decomp/match/ODELL.H: the better that header, the better the C.
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.setrecursionlimit(20000)
from ne import NE, load_ordinals, load_symbols  # noqa: E402
from odtool import ROOT, SYMS, game_file, read_functions  # noqa: E402
from ctypes16 import Types, INT, UINT, LONG, ULONG, CHAR, BYTE, VOID  # noqa: E402
import capstone  # noqa: E402
from capstone import x86  # noqa: E402

ne = NE(game_file('ODELL.EXE'))
DS = ne.segs[ne.autodata - 1].data
SYM = load_symbols(SYMS)
API = load_ordinals()
FUNCS = read_functions()
T = Types()
HDR = os.path.join(ROOT, 'decomp', 'match', 'ODELL.H')
if os.path.exists(HDR):
    for h in ('WINDOWS.H', 'MMSYSTEM.H', 'COMMDLG.H'):
        T.load(open(os.path.join(os.environ['BC31_DIR'], 'INCLUDE', h), encoding='latin-1').read().replace('\r', ''))
    h = open(HDR).read()
    T.load(h.split('/* --- generated')[0] if sys.argv[1:2] == ['infer'] else h)
GLOB = sorted((o, n, t) for n, (o, t) in T.vars.items())
RTL = {'rand': (INT, []), 'srand': (VOID, [UINT]), 'time': (LONG, [('ptr', LONG)]),
       'itoa': (('ptr', CHAR), [INT, ('ptr', CHAR), INT]), 'ltoa': (('ptr', CHAR), [LONG, ('ptr', CHAR), INT]),
       'memset': (('ptr', VOID), [('ptr', VOID), INT, UINT]), 'strcpy': (('ptr', CHAR), [('ptr', CHAR), ('ptr', CHAR)]),
       'strlen': (UINT, [('ptr', CHAR)]), 'strncpy': (('ptr', CHAR), [('ptr', CHAR), ('ptr', CHAR), UINT])}
CC = {'je': '==', 'jne': '!=', 'jl': '<', 'jge': '>=', 'jle': '<=', 'jg': '>',
      'jb': '<', 'jae': '>=', 'jbe': '<=', 'ja': '>', 'js': '<', 'jns': '>='}
NOT = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '<=': '>', '>': '<='}
missing = {}                                  # struct -> {(off, size)}: fields the header lacks
gsize, gcoef, gtype, gles = {}, {}, {}, set()   # globals the header lacks: sizes, index strides, types, far pointers
callargs = {}                                 # function -> [argument lists seen]
votes = {}                                    # (function, stack offset) -> types passed
rethint = {}                                  # function -> size of the value its callers use


def fname(sg, of):
    return SYM.get((sg, of), f'sub_{sg}_{of:04x}')


class E:
    __slots__ = ('k', 'a', 't')

    def __init__(self, k, *a, t=None):
        self.k, self.a, self.t = k, a, t

    def __repr__(self):
        return f'{self.k}{self.a}'


def same(x, y):
    if x is y:
        return True
    if isinstance(x, E) and isinstance(y, E):
        return x.k == y.k and x.k not in ('call', 'q') and len(x.a) == len(y.a) and all(same(p, q) for p, q in zip(x.a, y.a))
    if isinstance(x, (list, tuple)) and isinstance(y, (list, tuple)):
        return len(x) == len(y) and all(same(p, q) for p, q in zip(x, y))
    return type(x) is type(y) and x == y


def C(v, size=2):
    v &= (1 << 8 * size) - 1
    return E('c', v - (1 << 8 * size) if v >> (8 * size - 1) else v, size)


def isc(e, v=None):
    return isinstance(e, E) and e.k == 'c' and (v is None or e.a[0] == v)


# lvalue: E('lv', base, off, terms, size); base 'loc' (frame), 'glob' (DGROUP) or a far pointer E
def lv(base, off, terms, size):
    return E('lv', base, off, tuple(terms), size)


def lo(e):
    if e.k == 'c':
        return C(e.a[0], 2)
    if e.k == 'mk' or e.k == 'zext':
        return e.a[0]
    return E('lo', e)


def hi(e):
    if e.k == 'c':
        return C(e.a[0] >> 16, 2)
    if e.k == 'mk':
        return e.a[1]
    return E('hi', e)


def linear(e):
    """a word as (constant, [(coefficient, E)], base) with base None, 'bp' or the far pointer it is the offset of"""
    if e.k == 'c':
        return e.a[0], [], None
    if e.k == 'bp':
        return e.a[0], [], 'bp'
    if e.k == 'lo':
        x = e.a[0]
        if x.k == 'addr':
            b, o, t, _ = x.a[0].a
            return o, list(t), 'bp' if b == 'loc' else None if b == 'glob' else b
        if tyof(x)[0] in ('ptr', 'fn') or x.k == 'lv':
            return 0, [], x
    if e.k == 'bin' and e.a[0] in ('+', '-', '*', '<<'):
        op, x, y = e.a
        c1, t1, b1 = linear(x)
        c2, t2, b2 = linear(y)
        if op == '+' and not (b1 and b2):
            return c1 + c2, t1 + t2, b1 or b2
        if op == '-' and not t2 and not b2:
            return c1 - c2, t1, b1
        if op == '-' and not b1 and not b2 and not t1 and not c1:
            return -c2, [(-k, z) for k, z in t2], None
        if op in ('*', '<<') and c2 >= 0 and not t2 and not b2 and not b1:
            k = c2 if op == '*' else 1 << (c2 & 31)
            if c1 and t1:                                       # (x + 1) * 2 was not x * 2 + 2
                return 0, [(k, x)], None
            return c1 * k, [(q * k, z) for q, z in t1], None
    return 0, [(1, e)], None


def add(x, y, op='+'):
    if isc(x) and isc(y):
        return C(x.a[0] + y.a[0] if op == '+' else x.a[0] - y.a[0])
    if isc(y, 0):
        return x
    if x.k == 'bp' and isc(y):
        return E('bp', x.a[0] + (y.a[0] if op == '+' else -y.a[0]))
    return E('bin', op, x, y)


def dstr(a):
    a &= 0xffff
    e = DS.find(b'\0', a)
    s = DS[a:e]
    if e > a and all(32 <= c < 127 or c in (9, 10, 13) or c >= 0x80 for c in s):
        return '"' + s.decode('latin-1').replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t') + '"'
    return None


def combine(h, l):
    """the 32-bit value with these halves"""
    if h.k in ('ds', 'ss') and l.k == 'cond':
        return E('cond', l.a[0], combine(h, l.a[1]), combine(h, l.a[2]))
    if h.k == 'hi' and l.k == 'lo' and same(h.a[0], l.a[0]):
        if h.a[0].k == 'call' and h.a[0].a[0] in GUESSED and rethint.get(h.a[0].a[0]) != 'p':
            rethint[h.a[0].a[0]] = 4
        return h.a[0]
    if h.k == 'asgref':
        h = h.a[1]
    if isc(h) and isc(l):
        return C((h.a[0] << 16) | (l.a[0] & 0xffff), 4)
    if h.k == 'lv' and l.k == 'lv' and same(h.a[0], l.a[0]) and h.a[1] == l.a[1] + 2 and same(h.a[2], l.a[2]):
        return lv(l.a[0], l.a[1], l.a[2], 4)
    if h.k == 'fnseg' and l.k == 'fnoff':
        return E('fn', l.a[0])
    if h.k in ('ds', 'ss'):
        c, t, b = linear(l)
        if h.k == 'ss' and b == 'bp':
            return E('addr', lv('loc', c, t, 0))
        if h.k == 'ds' and b is None:
            return E('addr', lv('glob', c & 0xffff, t, 0))
    if h.k == 'hi':
        x = h.a[0]
        c, t, b = linear(l)
        if isinstance(b, E):
            if x.k == 'addr' and same(x.a[0].a[0], b):
                return E('addr', lv(b, c, t, 0))
            if same(x, b):
                return E('addr', lv(b, c, t, 0))
        if x.k == 'addr':
            pb = x.a[0].a[0]
            if pb == 'glob' and b is None or pb == 'loc' and b == 'bp':
                return E('addr', lv(pb, c & 0xffff if pb == 'glob' else c, t, 0))
    if h.k == 'hi' and h.a[0].k in ('zext', 'sext') and same(h.a[0].a[0], l):
        return h.a[0]
    if isc(h, 0):
        return E('zext', l, 'p')
    return E('mk', l, h)


# --- signedness ---------------------------------------------------------------------------
GU, GS, GP = set(), set(), []                 # for globals, parameters and fields: over all functions


def skey(x):
    if isinstance(x, E) and x.k == 'lv' and x.a[3] == 2:
        if x.a[0] == 'loc':
            return None if x.a[2] else x.a[1]
        if x.a[0] == 'glob':
            return ('glob', x.a[1] & 0xffff)
        try:
            t = tyof(x.a[0])
        except Exception:
            return None
        if t[0] == 'ptr' and t[1][0] == 'struct':
            return ('fld', t[1][1], x.a[1])
    return None


def vote(x, unsigned):
    k = skey(x)
    if k is not None:
        (F.u if unsigned else F.s).add(k)


def solve(u, s, pairs):
    out = set(u) - s
    for a, b in pairs:
        if a in out or b in out:
            continue
        out |= {k for k in (a, b) if k is not None and k not in s}
    return out


# --- types --------------------------------------------------------------------------------

class Fn:
    """what is known about the function being drafted, kept between passes"""
    def __init__(self):
        self.size = {}                        # frame offset -> access sizes
        self.type = {}                        # frame offset -> type hint
        self.uns = set()
        self.u, self.s, self.pairs = set(), set(), []
        self.temps = set()
        self.init = {}
        self.arr = {}
        self.words = set()                    # offsets read or written as words
        self.long = set()                     # offsets surely 32 bits wide


F = Fn()


def glob_at(off):
    best = None
    for o, n, t in GLOB:
        if o <= off < o + max(T.size(t), 1):
            best = (o, n, t)
    return best


def loc_at(off):
    """(start, type) of the local or parameter holding a frame offset"""
    for o, t in sorted(F.type.items(), key=lambda q: -T.size(q[1])):
        if o <= off < o + T.size(t):
            return o, t
    return None


def tyof(e):
    if e.t:
        return e.t
    k = e.k
    if k == 'c':
        return INT if e.a[1] == 2 else LONG if e.a[1] == 4 else CHAR
    if k == 'lv':
        r = resolve(e)
        return r[1]
    if k == 'addr':
        r = resolve(e.a[0], True)
        if r[1][0] == 'arr':
            return ('ptr', r[1][1])
        return ('ptr', r[1])
    if k == 'call':
        p = proto(e.a[0])
        n = e.a[0]
        return inferred.get(n) or (('ptr', VOID) if rethint.get(n) == 'p' else LONG if rethint.get(n) == 4 else INT) if n in GUESSED else p[0] if p and p[0] else INT
    if k in ('sext',):
        return LONG if len(e.a) == 1 else ('ptr', CHAR)
    if k == 'zext':
        return ULONG
    if k in ('lo', 'hi'):
        return UINT
    if k == 'bin':
        a, b = tyof(e.a[1]), tyof(e.a[2])
        if a[0] == 'ptr':
            return a
        if a[0] == 'int' and b[0] == 'int':
            if isc(e.a[2]) and not isc(e.a[1]):
                return a
            return a if a[1] > b[1] or (a[1] == b[1] and not a[2]) else b
        return a
    if k in ('neg', 'com', 'post'):
        return tyof(e.a[0])
    if k == 'cond':
        return tyof(e.a[1]) if not isc(e.a[1]) else tyof(e.a[2])
    if k == 'fn':
        return ('fn', e.a[0])
    if k == 'asgref':
        return tyof(e.a[1])
    if k == 'chain':
        return tyof(e.a[1])
    if k == 'huge':
        return ('ptr', CHAR)
    if k in ('mk', 'makelong'):
        return LONG
    return INT


def paren(s):
    return s if re.fullmatch(r'[\w.\[\]>-]+(\([^()]*\))?', s) and not s.startswith('-') else f'({s})'


def index(terms, off, stride):
    """take the index of an array with this stride out of the terms: (text, rest, off)"""
    rest, use = [], []
    for k, x in terms:
        if stride and k % stride == 0:
            use.append((k // stride, x))
        else:
            rest.append((k, x))
    n, off = divmod(off, stride)
    s = ''
    for k, x in use:
        t = rv(x, 12 if k == 1 else 13)
        t = t if k == 1 else f'{t} * {k}' if k > 0 else f'-{t}'
        s = t if not s else s + (' + ' + t if not t.startswith('-') else ' - ' + t[1:])
    if n or not s:
        if n > 0x7fff // stride:
            n -= 0x10000 // stride
        s = str(n) if not s else s + (f' + {n}' if n > 0 else f' - {-n}')
    return s, rest, off


def walk_type(text, t, off, terms, size, whole):
    """follow a type to an offset: (text, type, exact)"""
    while True:
        k = t[0]
        if whole and not off and not terms:
            return text, t, True
        if k == 'arr':
            i, terms, off = index(terms, off, T.size(t[1]))
            text, t = f'{text}[{i}]', t[1]
            continue
        if k == 'struct':
            if not terms and off == 0 and size == T.size(t):
                return text, t, True
            best = None
            for o, n, ft in T.structs[t[1]][1]:
                if o <= off < o + max(T.size(ft), 1):
                    best = (o, n, ft)
            if best and not (best[1].startswith('u_') and (best[0] != off or best[2][0] == 'arr')):
                text, off, t = f'{text}.{best[1]}', off - best[0], best[2]
                continue
            missing.setdefault(t[1], set()).add((off, size))
            return f'{text}.f_{off:02x}' + (f'[?? {rv(terms[0][1], 0)}*{terms[0][0]}]' if terms else ''), \
                {1: CHAR, 2: INT, 4: LONG}.get(size, INT), True
        break
    return text, t, not off and not terms and (whole or T.size(t) == size)


def resolve(e, whole=False):
    """(text, type) of an lvalue; whole: of the thing at its address, whatever its size"""
    base, off, terms, size = e.a
    fallback = {1: CHAR, 2: INT, 4: LONG}.get(size, INT)
    if e.t and e.t[0] == 'struct':
        p = rv(E('addr', lv(base, off, terms, 0)), 13)
        return f'*({e.t[1]} far *){p}', e.t
    terms = list(terms)
    if base == 'loc':
        at = loc_at(off)
        if at:
            r = walk_type(vname(at[0]), at[1], off - at[0], terms, size, whole)
            if r[2]:
                return fixptr(r[0]), r[1]
            q = {1: 'char', 2: 'int', 4: 'long'}.get(size)
            if q:
                return f'*({q} far *)&{r[0]}', fallback
            return f'{r[0]} /*?? +{off - at[0]} size {size}*/', fallback
        F.size.setdefault(off, set()).add(size)
        if terms:
            F.arr[off] = (min(k for k, _ in terms), size)
            return f'{vname(off)}[{index(terms, 0, size or 1)[0]}]', fallback
        return vname(off), UINT if off in F.uns and size == 2 else fallback
    if base == 'glob':
        g = glob_at(off & 0xffff)
        if not g and terms:
            g = min(((o, n, t) for o, n, t in GLOB if t[0] == 'arr' and 0 < o - (off & 0xffff) < 16 + T.size(t[1])), default=None)
        if g:
            r = walk_type(g[1], g[2], (off & 0xffff) - g[0], terms, size, whole)
            if r[2]:
                return fixptr(r[0]), r[1]
            return f'{r[0]} /*?? size {size}*/', r[1] if r[1][0] == 'int' else fallback
        gsize.setdefault(off & 0xffff, set()).add(size)
        if terms:
            gcoef.setdefault(off & 0xffff, set()).add(tuple(sorted(k for k, _ in terms)))
        return f'g_{off & 0xffff:04x}' + (f'[{index(terms, 0, size or 1)[0]}]' if terms else ''), fallback
    t = tyof(base)
    p = rv(base, 14)
    if t[0] == 'ptr' and t[1] != VOID:
        el = t[1]
        n = T.size(el)
        if n and (terms and all(k % n == 0 for k, _ in terms) or (not terms and off % n == 0 and off and el[0] == 'int') or
                  (terms and el[0] == 'struct') or (el[0] == 'struct' and not terms and not 0 <= off < n)):
            i, terms, off = index(terms, off, n)
            r = walk_type(f'{p}[{i}]', el, off, terms, size, whole)
            if r[2]:
                return fixptr(r[0]), r[1]
        elif el[0] in ('struct', 'arr'):
            r = walk_type(f'(*{p})', el, off, terms, size, whole)
            if r[2]:
                return fixptr(re.sub(r'^\(\*(.*?)\)\.(?=\w)', lambda m: m.group(1) + '->', r[0]) if r[0].startswith(f'(*{p}).')
                              else '*' + p if r[0] == f'(*{p})' else r[0]), r[1]
        elif not terms and not off and (whole or n == size):
            return f'*{rv(base, 13)}', el
    s = f'(char far *){p}'
    if off:
        s += f' + {off}' if off > 0 else f' - {-off}'
    for k, x in terms:
        s += f' + {rv(x, 13)}' + (f' * {k}' if k != 1 else '')
    if size == 8:
        fallback = ('struct', 'RECT')
    c = {1: 'char', 2: 'int', 4: 'long', 8: 'RECT'}.get(size, 'void')
    return (f'*({c} far *)({s})' if s.count(' + ') or off else f'*({c} far *){p}'), fallback


def fixptr(s):
    return s


def vname(off):
    if off in F.temps:
        return f'switch_temp_{-off:x}'
    return f'a_{off:x}' if off > 0 else f'v_{-off:x}'


def proto(n):
    return T.protos.get(n) or RTL.get(n)


# --- C text -------------------------------------------------------------------------------

PREC = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 10, '<=': 10, '>': 10, '>=': 10,
        '==': 9, '!=': 9, '&': 8, '^': 7, '|': 6, '&&': 5, '||': 4}


def wrap(s, p, want):
    return f'({s})' if p < want else s


def num(v):
    return str(v) if -10 < v < 1000 else hex(v) if v >= 0 else hex(v) if v < -4096 else str(v)


def rv(e, want=0):
    k = e.k
    if k == 'c':
        return wrap(num(e.a[0]), 14 if e.a[0] >= 0 else 13, want)
    if k == 'lv':
        s = resolve(e)[0]
        return wrap(s, 13 if s.startswith('*') else 15, want)
    if k == 'addr':
        l = e.a[0]
        if l.a[0] == 'glob' and not l.a[2]:
            g = glob_at(l.a[1])
            if not g and dstr(l.a[1]) is not None:
                return dstr(l.a[1])
            if not g and DS[l.a[1]:l.a[1] + 1] == b'\0' and not g:
                return f'"" /* {l.a[1]:04x} */'
        s, t = resolve(l, True)
        if t[0] == 'arr':
            return s
        if s.startswith('*') and not s.startswith('*('):
            return wrap(s[1:], 14, want)
        m = re.fullmatch(r'\*\((\w+) far \*\)\((.*)\)', s)
        if m:
            return wrap(m.group(2), 12, want)
        return wrap('&' + s, 13, want)
    if k == 'call':
        n, args = e.a
        p = proto(n)
        return f'{n}(' + ', '.join(arg(x, p[1][i] if p and i < len(p[1]) else None) for i, x in enumerate(args)) + ')'
    if k == 'bin':
        op, x, y = e.a
        p = PREC[op]
        if op == '+' and isc(y) and y.a[0] < 0:
            op, y = '-', C(-y.a[0], y.a[1])
        return wrap(f'{rv(x, p)} {op} {rv(y, p + 1)}', p, want)
    if k == 'cmp':
        op, x, y, uns = e.a
        p = PREC[op]
        a, b = rv(x, p), rv(y, p + 1)
        if tyof(x)[0] == 'ptr' and isc(y, 0):
            b = 'NULL'
        return wrap(f'{a} {op} {b}', p, want)
    if k in ('&&', '||'):
        # -> the same operator nests to the right without brackets
        p = PREC[k]
        q = 8 if k == '||' else p
        a, b = (rv(x, p if x.k == k else q) for x in e.a)
        return wrap(f'{a} {k} {b}', p, want)
    if k == 'bool':
        return rv(e.a[0], want)
    if k == 'truth':
        return rv(e.a[0], want)
    if k == 'not':
        return wrap('!' + rv(e.a[0], 13), 13, want)
    if k == 'neg':
        return wrap('-' + rv(e.a[0], 14), 13, want)
    if k == 'com':
        return wrap('~' + rv(e.a[0], 13), 13, want)
    if k == 'cond':
        return wrap(f'{rv(e.a[0], 4)} ? {rv(e.a[1], 4)} : {rv(e.a[2], 3)}', 3, want)
    if k == 'asgref':
        return rv(e.a[1], want)
    if k == 'chain':
        return wrap(f'{rv(e.a[1], 13)} {e.a[0]}= {rv(e.a[2], 2)}', 2, want)
    if k == 'post':
        return wrap(rv(e.a[0], 14) + e.a[1], 14, want)
    if k == 'abs':
        return f'abs({rv(e.a[0])})'
    if k == 'random':
        return f'random({rv(e.a[0])})'
    if k in ('lo', 'hi') and e.a[0].k == 'lv':
        l = e.a[0]
        s, y = resolve(lv(l.a[0], l.a[1] + (2 if k == 'hi' else 0), l.a[2], 2))
        if '??' not in s and y[0] == 'int' and not s.startswith('*('):
            return s
    if k == 'lo':
        x = e.a[0]
        if x.k in ('bin', 'chain') and x.a[0] in '/%*>>':
            return wrap(f'(int)({rv(x)})', 13, want)
        if x.k == 'call' and x.a[0] in GUESSED and rethint.get(x.a[0]) not in (4, 'p') and T.size(tyof(x)) <= 2:
            return rv(x, want)
        if x.k in ('call',) and T.size(tyof(x)) == 2:
            return rv(x, want)
        return wrap(f'(int){rv(x, 13)}', 13, want) if tyof(x)[0] == 'int' and x.k != 'lv' else f'LOWORD({rv(x)})'
    if k == 'hi':
        return f'HIWORD({rv(e.a[0])})'
    if k == 'makelong':
        return f'MAKELONG({rv(e.a[0])}, {rv(e.a[1])})'
    if k == 'huge':
        return wrap(f'(char huge *){rv(e.a[0], 13)} + {rv(e.a[1], 13)}', 12, want)
    if k == 'mk':
        return f'MAKELONG({rv(e.a[0])}, {rv(e.a[1])})'
    if k == 'sext' and len(e.a) > 1:
        return wrap(f'(LPSTR){rv(e.a[0], 13)}', 13, want)
    if k == 'sext':
        x = e.a[0]
        return wrap(f'(long)({rv(x)})' if x.k == 'bin' and x.a[0] == '*' else f'(long){rv(x, 13)}', 13, want)
    if k == 'zext':
        t = tyof(e.a[0])
        return wrap(('(long)' if t[0] == 'int' and not t[2] else '(long)(unsigned)') + rv(e.a[0], 13), 13, want)
    if k == 'zext8':
        return rv(e.a[0], want)
    if k == 'fn':
        return e.a[0]
    if k == 'cast':
        return wrap(f'({T.write(e.a[0])}){rv(e.a[1], 13)}', 13, want)
    if k == 'lob':
        return rv(e.a[0], want)
    if k == 'ds':
        return '??ds'
    if k == 'q':
        return '??' + str(e.a[0])
    return f'??{k}'


def arg(x, t):
    s = rv(x, 2)
    if t and x.k == 'sext' and len(x.a) > 1 and t[0] == 'ptr':
        return f'({T.write(t) if t[1] != CHAR else "LPCSTR"}){rv(x.a[0], 13)}'
    if t and x.k == 'sext' and T.size(t) == 4 and t[0] == 'int':
        return rv(x.a[0], 2)
    if t and t[0] == 'fn' and x.k == 'fn':
        return f'(FARPROC){x.a[0]}'
    if t and t[0] == 'ptr' and isc(x, 0):
        return 'NULL'
    if t and t[0] == 'ptr' and isc(x) and 0 < x.a[0] < 0x10000:
        return f'MAKEINTRESOURCE({num(x.a[0])})'
    if t and t[0] == 'ptr' and x.k == 'zext':
        return f'(LPSTR)(unsigned){rv(x.a[0], 13)}' if len(x.a) > 1 else f'MAKEINTRESOURCE({rv(x.a[0])})'
    if t and t[0] == 'ptr' and t[1] != VOID and x.k in ('sext', 'fn', 'bin'):
        return f'({T.write(t)}){rv(x, 13)}'
    return s


# --- statements ---------------------------------------------------------------------------
# a statement is a list [kind, ...]; a call is put down as a statement at once and taken back if its value is used

def contains(e, x):
    if e is x:
        return True
    if isinstance(e, E):
        return any(contains(a, x) for a in e.a)
    if isinstance(e, (list, tuple)):
        return any(contains(a, x) for a in e)
    return False


def emit(st, stmts):
    """C lines"""
    out = []
    pad = '    '

    def body(s):
        return [pad + x for x in emit(st, s)]

    def block(head, s):
        b = body(s)
        single = len(s) == 1 and s[0][0] in ('expr', 'asg', 'ret', 'break', 'continue', 'goto', 'inc')
        if single:
            return [head] + b
        return [head + ' {'] + b + ['}']
    for s in stmts:
        k = s[0]
        if k == 'expr':
            out.append(rv(s[1]) + ';')
        elif k == 'asg':
            e = s[3]
            t = tyof(s[2])
            r = rv(e, 2)
            if t[0] == 'ptr' and isc(e, 0):
                r = 'NULL'
            elif t[0] == 'ptr' and isc(e):
                r = f'({T.write(t)}){r}'
            elif t[0] == 'ptr' and e.k == 'addr' and '+' in r and '&' not in r and t[1] != VOID:
                r = f'({T.write(t)})({r})'
            elif s[1] == '=' and e.k == 'sext' and T.size(t) == 4:
                r = rv(e.a[0], 2)
            if s[1] != '=':
                r = rv(e, 2)
            out.append(f'{rv(s[2], 13)} {s[1]} {r};')
        elif k == 'inc':
            out.append(rv(s[1], 14) + s[2] + ';')
        elif k == 'if':
            if not s[2] and s[3]:
                out += block(f'if ({rv(s[1])})', [['empty']])
            else:
                out += block(f'if ({rv(s[1])})', s[2])
            if s[3] is not None:
                e = s[3]
                if out[-1] == '}':
                    out.pop()
                    close = '} '
                else:
                    close = ''
                if len(e) == 1 and e[0][0] == 'if':
                    b = emit(st, e)
                    out += [close + 'else ' + b[0]] + b[1:]
                else:
                    b = block(close + 'else', e)
                    out += b
        elif k == 'while':
            out += block(f'while ({rv(s[1])})', s[2])
        elif k == 'for':
            def one(x):
                return ', '.join(l.rstrip(';') for l in emit(st, x)) if x else ''
            out += block(f'for ({one(s[1])}; {rv(s[2]) if s[2] else ""}; {one(s[3])})', s[4])
        elif k == 'do':
            b = body(s[1])
            out += ['do {'] + b + [f'}} while ({rv(s[2])});']
        elif k == 'switch':
            out.append(f'switch ({rv(s[1])}) {{')
            for labels, b in s[2]:
                for l in labels:
                    out.append('default:' if l is None else f'case {num(l)}:')
                if b and b[0][0] == 'decl':
                    out += ['    {'] + body(b) + ['    }']
                else:
                    out += body(b)
            out.append('}')
        elif k == 'ret':
            out.append('return;' if s[1] is None else f'return {rv(s[1])};')
        elif k in ('break', 'continue'):
            out.append(k + ';')
        elif k == 'goto':
            out.append(f'goto L_{s[1]:04x};')
        elif k == 'label':
            out.append(f'L_{s[1]:04x}:' + (' ;' if s is stmts[-1] else ''))
        elif k == 'init':
            out.append(f'/*?? {vname(s[1])} is set here */')
        elif k == 'empty':
            out.append(';')
        elif k == 'decl':
            out += s[1] + ['']
        elif k == 'asm':
            out.append(f'/*?? {s[1]} */')
    return out


# --- execution ----------------------------------------------------------------------------

R16 = {x86.X86_REG_AX: 'ax', x86.X86_REG_BX: 'bx', x86.X86_REG_CX: 'cx', x86.X86_REG_DX: 'dx',
       x86.X86_REG_SI: 'si', x86.X86_REG_DI: 'di', x86.X86_REG_ES: 'es', x86.X86_REG_BP: 'bp', x86.X86_REG_SP: 'sp',
       x86.X86_REG_DS: 'ds', x86.X86_REG_SS: 'ss', x86.X86_REG_CS: 'cs'}
R32 = {x86.X86_REG_EAX: 'ax', x86.X86_REG_EBX: 'bx', x86.X86_REG_ECX: 'cx', x86.X86_REG_EDX: 'dx',
       x86.X86_REG_ESI: 'si', x86.X86_REG_EDI: 'di'}
R8 = {x86.X86_REG_AL: ('ax', 0), x86.X86_REG_AH: ('ax', 1), x86.X86_REG_BL: ('bx', 0), x86.X86_REG_CL: ('cx', 0),
      x86.X86_REG_DL: ('dx', 0), x86.X86_REG_DH: ('dx', 1), x86.X86_REG_CH: ('cx', 1), x86.X86_REG_BH: ('bx', 1)}
REG, IMM, MEM = x86.X86_OP_REG, x86.X86_OP_IMM, x86.X86_OP_MEM


class State:
    def __init__(self, o=None):
        self.r = dict(o.r) if o else {}
        self.e = dict(o.e) if o else {}
        self.stack = list(o.stack) if o else []
        self.flags = o.flags if o else None
        self.carry = None
        self.fresh = o.fresh if o else False
        self.freg = None

    def clear(self):
        self.r, self.e, self.flags, self.carry, self.fresh = {}, {}, None, None, False
        return self


def exactint(l):
    """a word known to be an int of its own, not half of something"""
    if l.k != 'lv':
        return False
    if l.a[0] == 'loc' and not loc_at(l.a[1]) or l.a[0] == 'glob' and not glob_at(l.a[1] & 0xffff):
        return False
    s, t = resolve(l)
    if re.search(r'\.[xy]$', s):
        return False
    return t[0] == 'int' and t[1] == 2 and '??' not in s and not s.startswith('*(')


class Stuck(Exception):
    pass


class Func:
    def __init__(self, sg, of):
        self.sg, self.of = sg, of
        seg = self.seg = ne.segs[sg - 1]
        ends = sorted(o for s, o in FUNCS if s == sg) + [len(seg.data)]
        self.end = ends[ends.index(of) + 1]
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)
        md.detail = True
        self.ins = {}
        self.order = []
        self.tables()
        a = of
        while a < self.end:
            if a in self.skip:
                a = self.skip[a]
                continue
            i = next(md.disasm(seg.data[a:a + 16], a, count=1), None)
            if i is None:
                break
            self.ins[a] = i
            self.order.append(a)
            a += i.size
        self.next = {a: b for a, b in zip(self.order, self.order[1:] + [self.end])}
        self.prev = {b: a for a, b in self.next.items()}
        # the epilogue starts after the last jump lands: 'lea sp,[bp-2]' or pops
        last = next(a for a in reversed(self.order) if self.ins[a].mnemonic in ('retf', 'ret'))
        self.pascal = self.ins[last].operands[0].imm if self.ins[last].operands else None
        a = last
        while self.ins[self.prev[a]].mnemonic in ('pop', 'dec', 'lea') and (
                self.ins[self.prev[a]].mnemonic != 'lea' or 'sp' in self.ins[self.prev[a]].op_str.split(',')[0]):
            a = self.prev[a]
        self.epi = a
        self.targets = {}
        for a, i in self.ins.items():
            t = self.target(a)
            if t is not None:
                self.targets.setdefault(t, []).append(a)
        # the pops at the end belong to a jump target, if there is one among them
        k = a = self.epi
        while a < last:
            if a in self.targets:
                k = a
            a = self.next[a]
        self.epi = k
        self.labels = set()

    def tables(self):
        self.skip = {}
        d = self.seg.data[self.of:self.end]
        for m in re.finditer(rb'\xb9(..)\xbb(..)\x2e\x8b\x07', d, re.S):
            n, tab = struct.unpack('<HH', m.group(1) + m.group(2))
            if self.of <= tab < self.end and n < 200:
                self.skip[tab] = tab + 4 * n
        for m in re.finditer(rb'\xb9(..)\xbb(..)(?:\x2e\x66|\x66\x2e)\x8b\x07', d, re.S):
            n, tab = struct.unpack('<HH', m.group(1) + m.group(2))
            if self.of <= tab < self.end and n < 200:
                self.skip[tab] = tab + 6 * n
        for m in re.finditer(rb'(?:\x83\xfb(.)|\x81\xfb(..))(?:\x77.|\x76\x03\xe9..)\xd1\xe3\x2e\xff\xa7(..)', d, re.S):
            n = (m.group(1)[0] if m.group(1) else struct.unpack('<H', m.group(2))[0]) + 1
            tab = struct.unpack('<H', m.group(3))[0]
            self.skip[tab] = tab + 2 * n

    def target(self, a):
        i = self.ins.get(a)
        if i is not None and i.mnemonic[0] == 'j' and i.operands and i.operands[0].type == IMM:
            return i.operands[0].imm & 0xffff
        return None

    def isjmp(self, a):
        return a in self.ins and self.ins[a].mnemonic == 'jmp' and self.target(a) is not None

    def thread(self, t):
        seen = set()
        while self.isjmp(t) and t not in seen:
            seen.add(t)
            t = self.target(t)
        return t

    # operands ---------------------------------------------------------------
    def reg(self, st, n):
        if n in st.e:
            return lo(st.e[n])
        if n in st.r:
            return st.r[n]
        if n in ('ss', 'ds', 'cs'):
            return E(n)
        if n == 'bp':
            return E('bp', 0)
        return E('q', n)

    def setreg(self, st, n, e):
        st.e.pop(n, None)
        st.r[n] = e
        if n == 'ax':
            st.fresh = True

    def reg32(self, st, n):
        if n in st.e:
            return st.e[n]
        return E('q', 'e' + n)

    def memlv(self, st, i, op, size=None):
        m = op.mem
        off = m.disp & 0xffff
        off = off - 0x10000 if off & 0x8000 else off
        seg = R16.get(m.segment)
        e = C(off)
        base = None
        for r in (m.base, m.index):
            if r:
                if r in R32:
                    raise Stuck('32-bit address')
                n = R16[r]
                if n == 'bp':
                    base = 'bp'
                    continue
                e = add(self.reg(st, n), e)
        c, t, b = linear(e)
        size = size or op.size
        if base == 'bp':
            return self.half(lv('loc', c, t, size))
        if seg == 'es':
            s = self.reg(st, 'es')
            if s.k == 'hi':
                x = s.a[0]
                if isinstance(b, E) and same(b, x):
                    return self.half(lv(x, c, t, size))
                if x.k == 'addr':
                    pb = x.a[0].a[0]
                    if isinstance(b, E) and same(b, pb):
                        return self.half(lv(pb, c, t, size))
                    if b is None and pb == 'glob' or b == 'bp' and pb == 'loc':
                        return self.half(lv(pb, c, t, size))
            full = combine(s, e)
            if full.k == 'addr':
                l = full.a[0]
                return self.half(lv(l.a[0], l.a[1], l.a[2], size))
            return lv(full, 0, [], size)
        if seg == 'ss' or b == 'bp':
            return self.half(lv('loc', c, t, size))
        if isinstance(b, E):
            return self.half(lv('glob', c & 0xffff, t + [(1, lo(b))], size))
        return self.half(lv('glob', c & 0xffff, t, size))

    def half(self, l):
        """a word access to half of something 32 bits wide"""
        b, o, t, size = l.a
        if size != 2:
            return l
        if b == 'loc' and not t:
            F.words.add(o)
        for d in (0, 2):
            x = lv(b, o - d, t, 4)
            if b == 'loc' and not t:
                at = loc_at(o - d)
                if at is None:
                    if o - d in F.long or 4 in F.size.get(o - d, ()) and not (o - d in F.words and o - d + 2 in F.words):
                        return E('lo' if d == 0 else 'hi', x)
                    continue
            if b == 'glob' and not glob_at((o - d) & 0xffff):
                continue
            keep = {k: set(v) for k, v in missing.items()}
            try:
                r = resolve(x)
            except Exception:
                r = None
            missing.clear()
            missing.update(keep)
            if r and r[1][0] in ('ptr', 'int', 'fn') and T.size(r[1]) == 4 and '??' not in r[0] and '.f_' not in r[0] and '>f_' not in r[0] \
                    and not r[0].startswith('*('):
                return E('lo' if d == 0 else 'hi', x)
        return l

    def reloc(self, i):
        for k in range(i.address, i.address + i.size):
            if k in self.seg.relocs:
                return self.seg.relocs[k][1], k - i.address
        return None, 0

    def get(self, st, i, op):
        if op.type == IMM:
            t, at = self.reloc(i)
            if t and t[0] == 'ord' and (t[1], t[2]) == ('KERNEL', 113):
                return E('ahshift')
            if t and t[0] == 'int':
                if t[1] == ne.autodata:
                    return E('ds')
                src = self.seg.relocs[i.address + at][0]
                return E('fnseg', fname(t[1], t[2])) if src & 15 == 2 else E('fnoff', fname(t[1], t[2]))
            return C(op.imm, op.size)
        if op.type == REG:
            if op.reg in R16:
                return self.reg(st, R16[op.reg])
            if op.reg in R32:
                return self.reg32(st, R32[op.reg])
            n, h = R8[op.reg]
            x = self.reg(st, n)
            if x.k == 'b8' and not h:
                return x.a[0]
            return E('hib' if h else 'lob', x) if not (isc(x)) else C(x.a[0] >> (8 * h), 1)
        l = self.memlv(st, i, op)
        return l

    def put(self, st, op, e, out, i, asg='='):
        """store; for memory a statement"""
        if op.type == REG:
            if op.reg in R16:
                self.setreg(st, R16[op.reg], e)
            elif op.reg in R32:
                n = R32[op.reg]
                st.r.pop(n, None)
                st.e[n] = e
                if n == 'ax':
                    st.fresh = True
            else:
                n, h = R8[op.reg]
                x = self.reg(st, n)
                if h:
                    st.e.pop(n, None)
                    st.r[n] = E('zext8', x.a[0]) if x.k == 'b8' and isc(e, 0) else E('mkb', x, e)
                else:
                    st.e.pop(n, None)
                    st.r[n] = E('b8', e)
                if n == 'ax':
                    st.fresh = True
            return
        self.store(st, self.memlv(st, i, op), e, out, asg)

    def store(self, st, l, e, out, asg='='):
        st.fresh = False
        if e.k == 'asgref':
            s = e.a[0]
            if isc(s[3]) and s in out:
                out.remove(s)
                e = E('chain', '' if s[1] == '=' else s[1][:-1], s[2], s[3])
            else:
                e = e.a[1]
        # two word stores that make one of 32 bits
        if out and out[-1][0] == 'asg' and out[-1][1] == asg == '=':
            p, pe = out[-1][2], out[-1][3]
            if p.k in ('hi', 'lo') and l.k in ('hi', 'lo') and p.k != l.k and same(p.a[0], l.a[0]):
                h, w = (pe, e) if p.k == 'hi' else (e, pe)
                x = combine(h, w)
                if x.k == 'call' and x.a[0] in GUESSED:
                    rethint[x.a[0]] = 'p'
                out[-1][2], out[-1][3] = p.a[0], self.used(out, x, out[-1])
                self.isptr(p.a[0], x)
                self.hint(p.a[0], out[-1][3])
                self.halves(st, p.a[0])
                return
            if p.k == 'lv' and l.k == 'lv' and same(p.a[0], l.a[0]) and same(p.a[2], l.a[2]) and p.a[3] == l.a[3] == 2 \
                    and abs(p.a[1] - l.a[1]) == 2:
                h, w = (pe, e) if p.a[1] > l.a[1] else (e, pe)
                x = combine(h, w)
                if h.k == w.k == 'lv' and x.k == 'lv' and tyof(x)[0] != 'ptr':      # one word after the other: two ints
                    x = E('mk', w, h)
                if x.k not in ('mk', 'c', 'zext') or (x.k == 'mk' and h.k == 'hi' and w.k == 'lo'):
                    d = lv(p.a[0], min(p.a[1], l.a[1]), p.a[2], 4)
                    out[-1][2], out[-1][3] = d, self.used(out, x, out[-1])
                    if d.a[0] == 'loc' and not d.a[2]:
                        F.size.setdefault(d.a[1], set()).add(4)
                        F.long.add(d.a[1])
                    if x.k == 'call' and x.a[0] in GUESSED:
                        rethint[x.a[0]] = 'p'
                    if h.k == w.k == 'lv':
                        self.point(d)
                        self.point(x)
                    else:
                        self.isptr(d, x)
                    self.hint(d, x)
                    self.halves(st, d)
                    return
        e = self.used(out, e)
        if l.k == 'lv':
            self.hint(l, e)
        if asg == '=' and e.k == 'chain' and e.a[0] in ('/', '%') and same(e.a[1], l):
            asg, e = e.a[0] + '=', e.a[2]
        out.append(['asg', asg, l, e])

    def isptr(self, l, x):
        """32 bits stored from dx:ax are a pointer; a long goes through eax"""
        t = tyof(x)
        t = t if t[0] == 'ptr' else ('fn', 'FARPROC') if t[0] == 'fn' else ('ptr', VOID)
        if l.k == 'lv' and l.a[0] == 'loc' and not l.a[2] and not loc_at(l.a[1]) and l.a[1] < 0:
            F.type[l.a[1]] = t
        elif l.k == 'lv' and l.a[0] == 'glob' and not l.a[2] and not glob_at(l.a[1] & 0xffff):
            gtype.setdefault(l.a[1] & 0xffff, []).append(t)

    def point(self, l):
        """32 bits copied by the word: a structure of two"""
        if l.k != 'lv':
            return
        if l.a[0] == 'loc' and not l.a[2] and not loc_at(l.a[1]):
            F.type[l.a[1]] = ('struct', 'POINT')
        elif tyof(l)[0] == 'int':
            l.t = ('struct', 'POINT')

    def halves(self, st, l):
        for r, v in list(st.r.items()):
            if v.k == 'asgref' and (v.a[1].k in ('lo', 'hi') and same(v.a[1].a[0], l) or v.a[1].k == 'lv' and same(v.a[1].a[0], l.a[0]) and
                                    same(v.a[1].a[2], l.a[2]) and v.a[1].a[1] - l.a[1] in (0, 2)):
                x = v.a[1]
                st.r[r] = E(x.k if x.k != 'lv' else 'lo' if x.a[1] == l.a[1] else 'hi', l)

    def hint(self, l, e):
        """a local takes the type of what is put in it"""
        if l.a[0] == 'glob' and not l.a[2] and not glob_at(l.a[1] & 0xffff):
            t = tyof(e)
            if t[0] in ('ptr', 'fn') or t in (UINT, LONG) or t[0] == 'struct':
                gtype.setdefault(l.a[1] & 0xffff, []).append(t)
        if l.k == 'lv' and l.a[0] == 'loc' and not l.a[2] and l.a[1] < 0 and l.a[1] not in F.type and l.a[3] == 4:
            t = tyof(e)
            if t[0] == 'ptr' and t[1][0] == 'arr':
                t = ('ptr', t[1][1])
            if e.k == 'lv' and t == LONG and '(' in resolve(e)[0]:
                return
            if t[0] == 'fn':
                F.type[l.a[1]] = ('fn', 'FARPROC')
            elif t[0] == 'ptr' and t[1][0] in ('struct', 'int') and T.size(t[1]):
                F.type[l.a[1]] = t
            elif t[0] == 'struct' and T.size(t) == 4:
                F.type[l.a[1]] = t

    def used(self, out, e, skip=None):
        """calls whose value is in e are no statements of their own"""
        for s in list(out):
            if s is not skip and s[0] == 'expr' and contains(e, s[1]):
                rethint.setdefault(s[1].a[0], 2)
                out.remove(s)
        return e

    def pushw(self, st, e):
        st.stack.append(e)

    def dopush(self, st, e, size):
        if size == 4:
            self.pushw(st, hi(e))
            self.pushw(st, lo(e))
        else:
            self.pushw(st, e)

    # calls ------------------------------------------------------------------
    def call(self, st, name, out, pascal):
        p = proto(name)
        words = st.stack
        if name in ('_wsprintf', 'wsprintf'):
            j = self.ins[self.next[self.at]]
            n = j.operands[1].imm // 2 if j.mnemonic == 'add' else 4
            a, k = [], len(words) - 1
            while n > 0:
                if n > 1 and (words[k - 1].k in ('hi', 'ds', 'ss') and combine(words[k - 1], words[k]).k not in ('mk', 'zext')):
                    a.append(combine(words[k - 1], words[k]))
                    n, k = n - 2, k - 2
                else:
                    a.append(words[k])
                    n, k = n - 1, k - 1
            e = E('call', 'wsprintf', tuple(a), t=INT)
            self.used(out, e)
            out.append(['expr', e])
            st.clear()
            st.r['ax'] = e
            return
        if name in ('F_SCOPY@', 'F_SPUSH@'):
            n = self.reg(st, 'cx').a[0]
            if name == 'F_SPUSH@':
                src = combine(self.reg(st, 'dx'), self.reg(st, 'ax'))
                l = src.a[0] if src.k == 'addr' else lv(src, 0, (), 0)
                for j in range(n // 2 - 1, -1, -1):
                    self.pushw(st, E('sw', lv(*l.a[:3], n), j))
                return
            s1, o1, s2, o2 = (words.pop(), words.pop(), words.pop(), words.pop())[::-1]
            dst, src = combine(s1, o1), combine(s2, o2)
            l1 = dst.a[0] if dst.k == 'addr' else lv(dst, 0, (), 0)
            l2 = src.a[0] if src.k == 'addr' else lv(src, 0, (), 0)
            for l, m in ((l1, l2), (l2, l1)):
                if l.a[0] == 'loc' and not loc_at(l.a[1]):
                    r = resolve(lv(*m.a[:3], n), True)
                    if T.size(r[1]) == n:
                        F.type[l.a[1]] = r[1]
                    elif n == 8:
                        F.type[l.a[1]] = ('struct', 'RECT')
            if l1.a[0] == 'loc' and l2.a[0] == 'glob' and not l2.a[2] and not glob_at(l2.a[1] & 0xffff):
                o = l2.a[1] & 0xffff
                rel = ne.segs[ne.autodata - 1].relocs
                if n == 8 and l1.a[1] not in F.arr:
                    F.type[l1.a[1]] = ('struct', 'RECT')
                    x = '{ ' + ', '.join(str(v) for v in struct.unpack_from('<4h', DS, o)) + ' }'
                elif any(o <= q < o + n for q in rel):
                    F.type[l1.a[1]] = ('arr', ('ptr', CHAR), n // 4)
                    x = '{ ' + ', '.join(dstr(rel[q][1][2] if q in rel else 0) or '""' for q in range(o, o + n, 4)) + ' }'
                elif dstr(o) is not None and len(dstr(o)) > 3:
                    F.type[l1.a[1]] = ('arr', CHAR, n)
                    x = dstr(o)
                else:
                    F.type[l1.a[1]] = ('arr', INT, n // 2)
                    x = '{ ' + ', '.join(str(v) for v in struct.unpack_from(f'<{n // 2}h', DS, o)) + ' }'
                F.init[l1.a[1]] = x
                out.append(['init', l1.a[1], x])
                st.clear()
                return
            out.append(['asg', '=', lv(*l1.a[:3], n), lv(*l2.a[:3], n)])
            st.clear()
            return
        if name in GUESSED:
            # what the caller pushes, by what it takes off again
            j = self.next[self.at]
            n = 0
            if self.ins[j].mnemonic == 'add' and self.ins[j].op_str.startswith('sp'):
                n = self.ins[j].operands[1].imm // 2
            else:
                while j in self.ins and self.ins[j].mnemonic == 'pop' and self.ins[j].op_str == 'cx':
                    n, j = n + 1, self.next[j]
            if pascal:
                n = sum((T.size(t) + 1) // 2 for t in p[1])
            if n or not p[1]:
                callargs.setdefault(name, set()).add(n)
            w = words[len(words) - n:]
            k, off = len(w) - 1, 6
            while k >= 0 and not pascal:
                if w[k].k == 'sw':
                    votes.setdefault((name, off), []).append(resolve(w[k].a[0])[1])
                    z = T.size(votes[(name, off)][-1]) // 2 or 1
                    k, off = k - z, off + 2 * z
                    continue
                if k and w[k - 1].k in ('hi', 'ds', 'ss', 'fnseg') and not (w[k - 1].k == 'hi' and w[k - 1].a[0].k in ('zext', 'sext', 'c')):
                    x = combine(w[k - 1], w[k])
                    if x.k not in ('mk', 'zext'):
                        y = tyof(x)
                        votes.setdefault((name, off), []).append(y)
                        k, off = k - 2, off + 4
                        continue
                k, off = k - 1, off + 2
        if p is None:
            args = None
        else:
            args = p[1]
        lst = []
        if args is None:
            lst = [E('q', 'args')]
            total = 0
        elif pascal:
            total = sum((max(T.size(t), 1) + 1) // 2 for t in args)
            w = words[len(words) - total:]
            if len(w) < total:
                raise Stuck(f'stack too short for {name}')
            j = 0
            for t in args:
                n = (max(T.size(t), 1) + 1) // 2
                lst.append(w[j] if n == 1 else combine(w[j], w[j + 1]))
                j += n
            del words[len(words) - total:]
        else:
            total = sum((max(T.size(t), 1) + 1) // 2 for t in args)
            if len(words) < total:
                raise Stuck(f'stack too short for {name}')
            j = len(words) - 1
            for t in args:
                n = (max(T.size(t), 1) + 1) // 2
                if n == 1:
                    lst.append(words[j])
                elif n == 2:
                    lst.append(combine(words[j - 1], words[j]))
                else:
                    x = words[j]
                    lst.append(x.a[0] if x.k == 'sw' else E('q', 'struct'))
                j -= n
        for x, t in zip(lst, args or []):
            if x.k == 'lv' and x.a[0] != 'loc' and x.a[3] == 4 and t == ('struct', 'POINT'):
                self.point(x)
            if x.k == 'lv' and x.a[0] == 'loc' and not x.a[2] and x.a[3] == 4 and t[0] == 'struct' and x.a[1] < 0 and not loc_at(x.a[1]):
                F.type[x.a[1]] = t
            if x.k == 'addr' and x.a[0].a[0] == 'loc' and not x.a[0].a[2] and not loc_at(x.a[0].a[1]) and t[0] == 'ptr' and t[1] != VOID \
                    and x.a[0].a[1] < 0:
                F.type[x.a[0].a[1]] = t[1]
                F.addr = getattr(F, 'addr', set()) | {x.a[0].a[1]}
        lst = [x.a[1] if x.k == 'asgref' else x for x in lst]
        for x, t in zip(lst, args or []):
            if name not in GUESSED and x.k == 'lv' and x.a[0] == 'glob' and not x.a[2] and not glob_at(x.a[1] & 0xffff) and t != ('ptr', VOID):
                gtype.setdefault(x.a[1] & 0xffff, []).append(t)
            if (name not in GUESSED or t[0] == 'ptr' and t[1][0] == 'struct') and x.k == 'lv' and x.a[0] == 'loc' and x.a[1] >= 6 and not x.a[2] and t[0] in ('ptr', 'struct') and t != ('ptr', VOID):
                votes.setdefault((self.name, x.a[1]), []).append(t)
            if name not in GUESSED and x.k == 'addr' and x.a[0].a[0] == 'glob' and not x.a[0].a[2] and not glob_at(x.a[0].a[1]) and t[0] == 'ptr' and t[1][0] == 'struct':
                gtype.setdefault(x.a[0].a[1] & 0xffff, []).append(t[1])
        lst = [x.a[0] if x.k in ('b8',) else x for x in lst]
        e = E('call', name, tuple(lst))
        self.used(out, e)
        out.append(['expr', e])
        keep = {k: v for k, v in st.r.items() if k in ('si', 'di')}
        st.clear()
        st.r.update(keep)
        if p and T.size(p[0]) == 4 or not p or name in GUESSED:
            st.r['ax'], st.r['dx'] = E('lo', e), E('hi', e)
        else:
            st.r['ax'] = e
            st.r['dx'] = E('hi', e)
        self.lastcall = e

    # one instruction ----------------------------------------------------------
    def step(self, a, st, out):
        i = self.ins[a]
        m = i.mnemonic
        ops = i.operands
        g = lambda n: self.get(st, i, ops[n])  # noqa: E731
        o32 = i.bytes[0] == 0x66 or i.bytes[:2] in (b'\x26\x66', b'\x66\x26')
        if m == 'nop':
            return
        if m == 'push':
            e = g(0)
            if ops[0].type == REG and ops[0].reg in (x86.X86_REG_SI, x86.X86_REG_DI, x86.X86_REG_CS) and e.k in ('q', 'cs'):
                if e.k == 'cs' and self.ins[self.next[a]].mnemonic == 'call':
                    return
                st.stack.append(e)
                return
            sz = 4 if o32 else 2
            if ops[0].type == IMM:
                e = C(ops[0].imm, sz) if e.k == 'c' else e
            if e.k == 'asgref':
                e = e.a[1]
            self.used(out, e)
            self.dopush(st, e, sz)
            st.fresh = False
            return
        if m == 'pop':
            sz = 4 if o32 else 2
            if ops[0].type == REG and ops[0].reg in R32 and sz == 4:
                l, h = st.stack.pop(), st.stack.pop()
                self.put(st, ops[0], combine(h, l), out, i)
            else:
                if not st.stack:
                    raise Stuck('pop of nothing')
                e = st.stack.pop()
                if ops[0].type == REG and R16.get(ops[0].reg) == 'cx' and self.cleaning(a):
                    return
                self.put(st, ops[0], e, out, i)
            return
        if m == 'add' and ops[0].type == REG and ops[0].reg == x86.X86_REG_SP:
            n = ops[1].imm // 2
            if len(st.stack) < n:
                raise Stuck('stack too short to clean')
            del st.stack[len(st.stack) - n:]
            return
        if m in ('mov', 'movsx', 'movzx'):
            e = g(1)
            if m == 'movsx':
                vote(self.plain(e), False)
                e = E('sext', self.plain(e)) if ops[0].size == 4 else E('sext8', e)
            elif m == 'movzx':
                e = self.plain(e)
                vote(e, True)
                e = E('zext', e) if ops[0].size == 4 else E('zext8', e)
            if ops[0].type == REG:
                if e.k == 'asgref':
                    e = e.a[1]
                self.put(st, ops[0], e, out, i)
                return
            src = e
            if ops[1].type == IMM and e.k == 'c':
                e = C(ops[1].imm, ops[0].size)
            if e.k == 'b8':
                e = e.a[0]
            l = self.memlv(st, i, ops[0])
            before = out[-1] if out else None
            self.store(st, l, e, out)
            if ops[1].type == REG and ops[1].reg not in R8 and src.k not in ('ds', 'ss', 'cs', 'hi', 'q') and out[-1] is not before or \
                    ops[1].type == REG and ops[1].reg in R32:
                r = R16.get(ops[1].reg) or R32.get(ops[1].reg)
                if ops[1].reg in R32 and l.k == 'lv' and l.a[0] == 'loc':
                    F.long.add(l.a[1])
                ref = E('asgref', out[-1], l)
                if ops[1].reg in R32:
                    st.r.pop(r, None)
                    st.e[r] = ref
                else:
                    st.e.pop(r, None)
                    st.r[r] = ref
            elif out[-1][0] == 'asg' and out[-1][2].k == 'lv' and out[-1][2].a[3] == 4:
                # dx:ax now is the variable
                x = out[-1][2]
                for r in ('ax', 'bx', 'dx'):
                    v = st.r.get(r)
                    if v is not None and v.k in ('asgref', 'lo', 'hi', 'bin', 'lv') and ops[1].type == REG:
                        pass
                self.rename(st, out[-1])
            return
        if m in ('les', 'lds'):
            e = self.memlv(st, i, ops[1], 4)
            if e.k == 'lv':
                e = lv(*e.a[:3], 4)
                if e.a[0] == 'glob' and not e.a[2]:
                    gles.add(e.a[1] & 0xffff)
                if e.a[0] == 'loc' and not e.a[2]:
                    F.size.setdefault(e.a[1], set()).add(4)
                    if not loc_at(e.a[1]):
                        F.size[e.a[1]].add('p')
                        F.long.add(e.a[1])
            n = R16[ops[0].reg]
            self.setreg(st, n, lo(e))
            st.r['es' if m == 'les' else 'ds'] = hi(e)
            return
        if m == 'lea':
            if ops[0].reg == x86.X86_REG_SP:
                return
            e = C(ops[1].mem.disp)
            off = C(ops[1].mem.disp).a[0]
            e = E('bp', off)
            for r in (ops[1].mem.base, ops[1].mem.index):
                if r and R16[r] != 'bp':
                    e = add(e, self.reg(st, R16[r]))
            self.put(st, ops[0], e, out, i)
            return
        if m in ('add', 'sub', 'and', 'or', 'xor', 'imul', 'shl', 'sal', 'sar', 'shr', 'adc', 'sbb'):
            return self.arith(a, i, m, ops, st, out, o32)
        if m in ('inc', 'dec'):
            op = '+' if m == 'inc' else '-'
            if ops[0].type == MEM:
                l = self.memlv(st, i, ops[0])
                for r, v in list(st.r.items()):
                    if same(v, l):
                        st.r[r] = E('post', l, op * 2)
                        return
                for q in range(len(st.stack)):
                    if same(st.stack[q], l):
                        st.stack[q] = E('post', l, op * 2)
                        return
                out.append(['inc', l, op * 2])
                st.flags = (l, C(0))
                st.fresh = False
            else:
                x = g(0)
                if x.k == 'negc':
                    e = E('not', x.a[0]) if m == 'inc' else E('q', 'negc')
                else:
                    e = add(self.plain(x), C(1), op) if ops[0].size == 2 else E('bin', op, x, C(1, 4))
                self.put(st, ops[0], e, out, i)
                st.flags = (e, C(0))
            return
        if m in ('neg', 'not'):
            x = self.plain(g(0))
            e = E('neg' if m == 'neg' else 'com', x)
            self.put(st, ops[0], e, out, i)
            st.flags = (e, C(0))
            st.carry = ('neg', x)
            return
        if m in ('cwd', 'cdq'):
            if o32:
                st.e['dx'] = E('sgn', self.reg32(st, 'ax'))
            else:
                x = self.plain(self.reg(st, 'ax'))
                st.r['dx'] = E('hi', E('sext', x, 'w'))
                st.e.pop('dx', None)
                st.e.pop('ax', None)
                st.r['ax'] = E('lo', st.r['dx'].a[0])
            return
        if m in ('cbw', 'cwde'):
            x = self.reg(st, 'ax')
            st.r['ax'] = E('zext8', x.a[0] if x.k == 'b8' else x)
            return
        if m in ('idiv', 'div', 'imul', 'mul'):
            y = self.plain(g(0))
            if ops[0].size == 4:
                x = self.reg32(st, 'ax')
                if y.k == 'c' and y.a[0] == 0x8000 and x.k == 'bin' and x.a[0] == '*' and x.a[1].k == 'sext' and x.a[1].a[0].k == 'call' \
                        and x.a[1].a[0].a[0] == 'rand':
                    n = x.a[2]
                    n = C(n.a[0]) if isc(n) else n.a[0] if n.k == 'sext' else n
                    self.used(out, x)
                    r = E('random', n)
                    r.a = (n, x.a[1].a[0])
                    st.e['ax'] = E('sext', r)
                    st.e.pop('dx', None)
                    return
                st.e['ax'], st.e['dx'] = E('bin', '/', x, y), E('bin', '%', x, y)
                return
            x, d = self.reg(st, 'ax'), self.reg(st, 'dx')
            if x.k == 'lo' and x.a[0].k == 'sext' and d.k == 'hi':
                x = x.a[0].a[0]
            elif m == 'div':
                vote(x, True)
                x = E('cast', UINT, x) if tyof(x) == INT else x
            else:
                x = combine(d, x)
            q = self.prev[a]
            q2 = self.prev.get(q)
            if y.k == 'c' and q2 in self.ins and self.ins[q].mnemonic in ('cdq', 'cwd', 'xor') and self.ins[q2].op_str.startswith('ax, word ptr') and \
                    self.prev.get(q2) in self.ins and self.ins[self.prev[q2]].op_str.startswith('bx, ') and x.k == 'lv':
                st.r['ax'], st.r['dx'] = E('chain', '/', x, y), E('chain', '%', x, y)
                st.fresh = True
                return
            st.r['ax'], st.r['dx'] = E('bin', '/', x, y), E('bin', '%', x, y)
            st.e.pop('ax', None)
            st.e.pop('dx', None)
            st.fresh = True
            return
        if m == 'shld':
            x = self.reg32(st, 'ax')
            st.r['dx'], st.r['ax'] = hi(x), lo(x)
            st.e.clear()
            return
        if m in ('cmp', 'test'):
            return self.compare(a, i, m, ops, st, out)
        if m in ('lcall', 'call'):
            self.at = a
            t, _ = self.reloc(i)
            if m == 'call':
                if ops[0].type != IMM:
                    raise Stuck('call through a pointer')
                name = fname(self.sg, ops[0].imm & 0xffff)
            elif t and t[0] == 'ord':
                name = API.get((t[1], t[2]), f'{t[1]}_{t[2]}')
                self.call(st, name, out, True)
                return
            elif t:
                name = fname(t[1], t[2])
            else:
                raise Stuck('call through a pointer')
            if st.stack and st.stack[-1].k == 'cs':
                st.stack.pop()
            self.call(st, name, out, name in PASCAL)
            return
        raise Stuck(f'{i.mnemonic} {i.op_str}')

    def cleaning(self, a):
        """is this 'pop cx' the caller's cleaning up after a call?"""
        p = self.prev.get(a)
        while p is not None and self.ins[p].mnemonic == 'pop' and self.ins[p].op_str == 'cx':
            p = self.prev[p]
        return self.ins[p].mnemonic in ('lcall', 'call')

    def rename(self, st, s):
        """after p = value, the registers that hold the halves of the value hold those of p"""
        x = s[3]
        for r, v in list(st.r.items()):
            if x.k == 'addr':
                h, w = E('hi', x), None
            if v.k in ('lo', 'hi') and same(v.a[0], x):
                st.r[r] = E(v.k, s[2])
            elif v.k == 'hi' and x.k == 'addr' and isinstance(x.a[0].a[0], E) and same(v.a[0], x.a[0].a[0]):
                st.r[r] = E('hi', s[2])
            elif v.k == 'bin' and x.k == 'addr' and same(list(linear(v)), [x.a[0].a[1], list(x.a[0].a[2]), x.a[0].a[0]]):
                st.r[r] = E('lo', s[2])

    def plain(self, e):
        return e.a[1] if e.k == 'asgref' else e.a[0] if e.k == 'b8' else e

    def arith(self, a, i, m, ops, st, out, o32):
        op = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^', 'imul': '*', 'shl': '<<', 'sal': '<<', 'sar': '>>', 'shr': '>>',
              'adc': '+', 'sbb': '-'}[m]
        size = ops[0].size
        if m == 'imul' and len(ops) == 1:
            y = self.plain(self.get(st, i, ops[0]))
            x = self.plain(self.reg(st, 'ax'))
            st.e.pop('ax', None)
            st.r['ax'] = E('bin', '*', x, y, t=INT)
            st.r.pop('dx', None)
            st.fresh = True
            return
        if m == 'imul' and len(ops) == 3:
            x, y = self.plain(self.get(st, i, ops[1])), self.get(st, i, ops[2])
            y = C(ops[2].imm, size)
            self.put(st, ops[0], E('bin', '*', x, y), out, i)
            return
        y = self.get(st, i, ops[1]) if len(ops) > 1 else C(1)
        if y.k == 'lob' and y.a[0].k == 'ahshift':
            x = self.get(st, i, ops[0])
            self.put(st, ops[0], E('hshift', x), out, i)
            return
        if m in ('shl', 'sal', 'sar', 'shr') and y.k in ('lob',):
            y = y.a[0]
        if ops[0].type == MEM:
            y = self.plain(y)
            if y.k == 'c' and ops[1].type == IMM:
                y = C(ops[1].imm, size)
            l = self.memlv(st, i, ops[0])
            if m in ('adc', 'sbb') and out and out[-1][0] == 'asg' and out[-1][1] in ('+=', '-='):
                p = out[-1]
                full = p[2].a[0] if p[2].k == 'lo' else lv(*p[2].a[:3], 4)
                p[2], p[3] = full, combine(y, p[3])
                return
            self.store(st, l, y, out, op + '=')
            st.flags = (l, C(0))
            return
        x = self.get(st, i, ops[0])
        # or ax,ax: a test of the register
        if m == 'or' and ops[1].type == REG and ops[0].reg == ops[1].reg:
            st.flags = (self.embed(x, out), C(0, size))
            st.freg = a
            return
        if m == 'or' and x.k == 'asgref' and y.k == 'hi':
            x = x.a[1]
        if m == 'or' and x.k in ('lo', 'hi') and y.k in ('lo', 'hi') and x.k != y.k and same(x.a[0], y.a[0]):
            self.used(out, x)
            z = x.a[0]
            if out and out[-1][0] == 'asg' and same(out[-1][2], z) and self.ins[self.prev[a]].mnemonic == 'mov':
                s = out.pop()
                z = E('chain', '', s[2], s[3])
            st.flags = (z, C(0, 4))
            return
        if m == 'or' and x.k == 'lv' and y.k == 'lv' and combine(x, y).k == 'lv' or m == 'or' and x.k == 'lv' and y.k == 'lv' and combine(y, x).k == 'lv':
            w = combine(x, y)
            st.flags = (w if w.k == 'lv' else combine(y, x), C(0, 4))
            return
        if m == 'xor' and ops[1].type == REG and ops[0].reg == ops[1].reg or m == 'sub' and ops[1].type == REG and ops[0].reg == ops[1].reg:
            self.put(st, ops[0], C(0, size), out, i)
            return
        if m == 'sbb' and ops[1].type == REG and ops[0].reg == ops[1].reg:
            self.put(st, ops[0], E('negc', st.carry[1]) if st.carry and st.carry[0] == 'neg' else E('q', 'sbb'), out, i)
            return
        # abs(): cwd / xor ax,dx / sub ax,dx
        if m == 'xor' and y.k == 'hi' and y.a[0].k == 'sext' and same(x, E('lo', y.a[0])):
            self.put(st, ops[0], E('absx', y.a[0].a[0]), out, i)
            return
        if m == 'sub' and x.k == 'absx':
            self.put(st, ops[0], E('abs', x.a[0]), out, i)
            st.flags = (E('abs', x.a[0]), C(0))
            return
        x, y = self.plain(x), self.plain(y)
        if m == 'add' and x.k == 'hshift' and x.a[0].k == 'hi':
            s = x.a[0].a[0]                                     # the sum of the offset and the pointer's low word
            z = s.a[2] if s.k == 'bin' else s
            if z.k == 'zext':
                h = E('huge', combine(y, z.a[0]), s.a[1])
                for r, v in list(st.r.items()):
                    if v.k == 'lo' and same(v.a[0], s):
                        st.r[r] = lo(h)
                self.put(st, ops[0], hi(h), out, i)
                return
        if m in ('adc', 'sbb') and st.carry and st.carry[0] in '+-':
            _, xl, yl, r = st.carry
            e = E('bin', op, combine(x, xl), combine(y, yl))
            if e.a[1].k == 'lv' and tyof(e.a[1])[0] == 'ptr':
                pass
            st.r[r], st.r[R16[ops[0].reg]] = lo(e), hi(e)
            st.e.clear()
            return
        if size == 4:
            if ops[1].type == IMM:
                y = C(ops[1].imm, 1 if op in ('<<', '>>') else 4)
            if op == '>>' and isc(y, 16):
                e = E('zext', hi(x))
                st.r.pop(R32[ops[0].reg], None)
                st.e[R32[ops[0].reg]] = e
                st.fresh = True
                return
            e = E('bin', op, x, y)
            if op == '|':
                for p, q in ((x, y), (y, x)):
                    if (p.k == 'zext' or isc(p, 0)) and q.k == 'bin' and q.a[0] == '<<' and isc(q.a[2], 16) and q.a[1].k == 'zext':
                        e = E('makelong', C(0) if isc(p) else p.a[0], q.a[1].a[0])
        elif op in '+-' and size == 2:
            e = add(x, y, op)
            st.carry = (op, x, y, R16.get(ops[0].reg))
        else:
            if ops[1].type == IMM if len(ops) > 1 else False:
                y = C(ops[1].imm, size)
            e = E('bin', op, x, y)
            if m == 'sar' and isc(y) and x.k == 'bin' and x.a[0] == '-' and x.a[1].k == 'lo' and x.a[2].k == 'hi' and x.a[1].a[0].k == 'sext' and \
                    same(x.a[1].a[0], x.a[2].a[0]) and y.a[0] == 1:
                e = E('bin', '/', x.a[1].a[0].a[0], C(2))
            if m == 'shr' and size == 2 and tyof(x) == INT:
                vote(x, True)
                e = E('bin', op, E('cast', UINT, x) if tyof(x) == INT else x, y)
        self.used(out, e)
        c = st.carry
        self.put(st, ops[0], e, out, i)
        st.carry = c
        st.flags = (e, C(0, size))

    def embed(self, x, out):
        """a register that was just stored, tested: if ((x = f()) != 0)"""
        if x.k == 'asgref':
            s = x.a[0]
            if out and out[-1] is s:
                out.pop()
                return E('chain', '' if s[1] == '=' else s[1][:-1], s[2], s[3])
            return x.a[1]
        self.used(out, x)
        return self.plain(x)

    def compare(self, a, i, m, ops, st, out):
        x, y = self.get(st, i, ops[0]), self.get(st, i, ops[1])
        if ops[1].type == IMM and y.k == 'c':
            y = C(ops[1].imm, ops[0].size)
            if ops[0].type == REG:
                x = self.embed(x, out)
                st.freg = a
        x, y = self.plain(x), self.plain(y)
        self.used(out, x)
        self.used(out, y)
        if m == 'test':
            st.flags = (E('bin', '&', x, y), C(0, ops[0].size))
        else:
            st.flags = (x, y)

    # control flow -----------------------------------------------------------
    def livein(self, a):
        if a not in self.live:
            self.live[a] = self.livein1(a)
        return self.live[a]

    def livein1(self, a):
        """registers the code at a uses without setting them first; 'stack' if it takes from the stack"""
        live, dead, depth = set(), set(), 0
        for _ in range(60):
            if a == self.epi and self.ret not in (None, VOID):
                live |= {'ax'} - dead
            if a not in self.ins or a == self.epi:
                break
            i = self.ins[a]
            if self.isjmp(a):
                a = self.target(a)
                continue
            rd, wr = i.regs_access()
            m = i.mnemonic
            if m == 'xor' and len(i.operands) == 2 and i.operands[0].reg == i.operands[1].reg:
                rd = []
            if m in ('lcall', 'call'):
                p = None
                t, _ = self.reloc(i)
                n = fname(self.sg, i.operands[0].imm & 0xffff) if m == 'call' and i.operands[0].type == IMM else \
                    API.get((t[1], t[2])) if t and t[0] == 'ord' else fname(t[1], t[2]) if t and t[0] == 'int' else None
                p = proto(n) if n else None
                if p and sum((max(T.size(t), 1) + 1) // 2 for t in p[1]) > depth:
                    live.add('stack')
                break
            if m == 'push':
                depth += 2 if i.bytes[0] == 0x66 or i.bytes[:2] == b'\x26\x66' else 1
            elif m == 'pop':
                depth -= 1
                if depth < 0:
                    live.add('stack')
                    break
            elif m == 'add' and i.op_str.startswith('sp') and depth < i.operands[1].imm // 2:
                live.add('stack')
                break
            for r in rd:
                n = R16.get(r) or R32.get(r) or (R8.get(r) or (None,))[0]
                if n in ('ax', 'bx', 'cx', 'dx', 'es', 'si', 'di') and n not in dead:
                    live.add(n)
            if m == 'les':
                dead.add('es')
            for r in wr:
                n = R16.get(r) or R32.get(r) or (R8.get(r) or (None,))[0]
                if n:
                    dead.add(n)
            if m[0] == 'j' or m == 'retf':
                break
            a = self.next[a]
        return live - {'si', 'di'}

    def tail(self, t, st, out, depth):
        """follow a jump into the middle of a statement (merged tails) to that statement's end"""
        for _ in range(80):
            if t == self.epi or t not in self.ins:
                return t
            live = self.livein(t)
            if self.isjmp(t):
                t = self.target(t)
                continue
            if not live and len(st.stack) <= depth:
                return t
            if self.ins[t].mnemonic[0] == 'j':
                raise Stuck(f'tail at {t:04x}')
            self.step(t, st, out)
            t = self.next[t]
        raise Stuck('long tail')

    def cond(self, a, st):
        i = self.ins[a]
        if st.flags is None or i.mnemonic not in CC:
            raise Stuck(f'{i.mnemonic} without flags')
        x, y = st.flags
        op = CC[i.mnemonic]
        uns = i.mnemonic in ('jb', 'jae', 'jbe', 'ja')
        if uns:
            F.pairs.append((skey(x), skey(y)))
        elif i.mnemonic in ('jl', 'jge', 'jle', 'jg'):
            vote(x, False)
            vote(y, False)
        if isc(y, 0) and op == '!=' and x.k in ('bin',) and x.a[0] == '&':
            return E('truth', x)
        if isc(y, 0) and op == '==' and x.k in ('bin',) and x.a[0] == '&':
            return E('not', x)
        if isc(y, 0) and x.k == 'not':
            return x if op == '!=' else self.negate(x)
        return E('cmp', op, x, y, uns)

    def negate(self, c):
        if c.k == 'cmp':
            return E('cmp', NOT[c.a[0]], *c.a[1:])
        if c.k == '&&':
            return E('||', self.negate(c.a[0]), self.negate(c.a[1]))
        if c.k == '||':
            return E('&&', self.negate(c.a[0]), self.negate(c.a[1]))
        if c.k == 'not':
            return E('truth', c.a[0])
        if c.k == 'truth':
            return E('not', c.a[0])
        return E('not', c)

    def chain(self, a, st, end, out):
        """the conditional jump at a and the ones that go on with the same condition:
        (condition of falling into 'after', after, other way out, state)"""
        nodes, jumps = [], set()
        start = -1
        while True:
            jumps |= {a, self.next[a]}
            c = self.cond(a, st)
            t, n = self.target(a), self.next[a]
            if self.isjmp(n) and self.next[n] == t and n not in self.targets:
                yes, no, after = t, self.target(n), t
            else:
                yes, no, after = t, n, n
                if t == n:
                    c = self.negate(c)
            nodes.append([start, c, yes, no, after, State(st)])
            if after >= end or len(nodes) > 24:
                break
            # does the code after it only lead up to another jump?
            s2, o2, b = State(st), [], after
            if any(self.target(x) == after and x not in jumps for x in self.targets.get(after, [])):
                s2.r, s2.e = {k: v for k, v in s2.r.items() if k in ('si', 'di')}, {}
            try:
                while b in self.ins and b < end and self.ins[b].mnemonic[0] != 'j' and not self.table(b) and self.ins[b].mnemonic != 'retf':
                    self.step(b, s2, o2)
                    b = self.next[b]
            except Stuck:
                break
            if b >= end or b not in self.ins or self.ins[b].mnemonic not in CC or self.isswitch(b, s2):
                break
            flat = s2.flags
            if any(s[0] != 'expr' or not contains(flat, s[1]) for s in o2) or len(s2.stack) != len(st.stack):
                break
            start, a, st = after, b, s2
        for n in range(len(nodes), 0, -1):
            r = self.reduce([list(x) for x in nodes[:n]])
            if r:
                return r
        raise Stuck('condition')

    def reduce(self, ns):
        after, st = ns[-1][4], ns[-1][5]
        # long jumps in a chain share their targets through jumps: compare what they lead to
        while len(ns) > 1:
            for j in range(len(ns) - 1):
                p, q = ns[j], ns[j + 1]
                ref = [x for x in ns if x is not p and q[0] in (x[2], x[3])]
                if ref or q[0] not in (p[2], p[3]):
                    continue
                if p[2] == q[0] and p[3] == q[3]:
                    m = E('&&', p[1], q[1])
                elif p[3] == q[0] and p[2] == q[2]:
                    m = E('||', p[1], q[1])
                elif p[2] == q[0] and p[3] == q[2]:
                    m = E('||', self.negate(p[1]), q[1])
                elif p[3] == q[0] and p[2] == q[3]:
                    m = E('&&', self.negate(p[1]), q[1])
                else:
                    continue
                m = self.pair(m)
                ns[j:j + 2] = [[p[0], m, q[2], q[3], q[4], q[5]]]
                break
            else:
                return None
        _, c, yes, no, _, _ = ns[0]
        if yes == after:
            return c, after, no, st
        if no == after:
            return self.negate(c), after, yes, st
        return None

    def pair(self, m):
        """HIWORD(a) == HIWORD(b) && LOWORD(a) == LOWORD(b) is a == b"""
        x, y = m.a
        if x.k == y.k == 'cmp' and (m.k == '&&' and x.a[0] == y.a[0] == '==' or m.k == '||' and x.a[0] == y.a[0] == '!='):
            p, q = combine(x.a[1], y.a[1]), combine(x.a[2], y.a[2])
            if p.k not in ('mk', 'zext') and q.k not in ('mk', 'zext'):
                return E('cmp', x.a[0], p, q, False)
        return m

    def table(self, a):
        """a switch's search of a value table starts here"""
        i = self.ins[a]
        return i.mnemonic == 'mov' and i.op_str.startswith('cx,') and self.ins.get(self.next[a]) is not None and \
            self.next[self.next[a]] in self.ins and 'cs:[bx]' in self.ins[self.next[self.next[a]]].op_str

    def isswitch(self, a, st):
        return self.compares(a, st) is not None or self.indexed(a) is not None

    def compares(self, a, st):
        """mov ax,x / cmp ax,1 / je .. / cmp ax,2 / je .. / jmp default"""
        i = self.ins[a]
        if st.freg is None or self.next[st.freg] != a:
            return None
        cases, p = [], st.freg
        while True:
            c, j = self.ins.get(p), self.ins.get(self.next.get(p))
            if c is None or j is None:
                return None
            if c.mnemonic == 'cmp' and re.match(r'ax, (-?\w+)$', c.op_str) and c.operands[1].type == IMM:
                v = C(c.operands[1].imm).a[0]
            elif c.mnemonic == 'or' and c.op_str == 'ax, ax':
                v = 0
            else:
                break
            if j.mnemonic == 'je':
                cases.append((v, self.target(j.address)))
                p = self.next[j.address]
            elif j.mnemonic == 'jne' and self.isjmp(self.next[j.address]) and self.target(j.address) == self.next[self.next[j.address]]:
                cases.append((v, self.target(self.next[j.address])))
                p = self.target(j.address)
            else:
                return None
        if not cases or not self.isjmp(p):
            return None
        if len(cases) == 1 and self.ins[a].mnemonic == 'jne':
            return None
        if len(cases) == 1 and cases[0][1] == self.next[p] or self.target(p) < p or any(q <= p for _, q in cases):
            return None
        return cases, self.target(p), self.next[p]

    def indexed(self, a):
        i = self.ins[a]
        t, n = self.target(a), self.next[a]
        if i.mnemonic == 'jbe' and self.isjmp(n):
            d, n = self.target(n), t
        elif i.mnemonic == 'ja':
            d = t
        else:
            return None
        if self.ins[n].op_str != 'bx, 1' or 'cs:[bx' not in self.ins[self.next[n]].op_str:
            return None
        j = self.ins[self.next[n]]
        tab = j.operands[0].mem.disp & 0xffff
        cnt = (self.skip[tab] - tab) // 2
        return [(k, struct.unpack_from('<H', self.seg.data, tab + 2 * k)[0]) for k in range(cnt)], d, self.next[self.next[n]]

    def switch(self, x, cases, dflt, start, end, st, ctx, out):
        labels = {}
        for v, t in cases:
            if t != dflt or True:
                labels.setdefault(t, []).append(v)
        # a table's holes go to the default
        for v, t in [c for c in cases if c[1] == dflt]:
            labels[dflt].remove(v)
        if dflt in labels and not labels[dflt]:
            del labels[dflt]
        last = max(list(labels) + [dflt])
        first = min(list(labels) + [dflt])
        outs = {}
        for a in self.order:
            if start <= a < last and self.isjmp(a):
                t = self.target(a)
                if t >= last and t <= max(end, self.epi) and not (self.thread(t) == self.epi and self.ret not in (None, VOID)):
                    outs[t] = outs.get(t, 0) + 1
        if dflt == last:
            beyond = {t: n for t, n in outs.items() if t > last}
            pe = self.prev[last]
            if self.isjmp(dflt) and dflt not in outs and (self.target(dflt) == self.next[dflt] or
                                                          self.isjmp(self.next[dflt]) and self.next[dflt] <= end):
                beyond, brk0 = {}, self.next[dflt]
            else:
                brk0 = last
            # a default at the end: the case before it jumps past it
            if self.isjmp(pe) and self.target(pe) > last and self.target(pe) <= end:
                brk = self.target(pe)
            elif beyond and dflt not in outs:
                brk = max(beyond, key=lambda t: (beyond[t], -t))
                if brk > end:
                    brk = last
            else:
                brk = brk0
        else:
            # the last case ends where the breaks go
            c = {t: n for t, n in outs.items() if t > last and t <= end}
            for a in self.order:
                if last <= a < end and self.isjmp(a) and self.target(a) == self.next[a]:
                    c[self.next[a]] = c.get(self.next[a], 0) + 1
                    break
            brk = max(c, key=lambda t: (c[t], -t)) if c else end
        if dflt != brk:
            labels.setdefault(dflt, []).append(None)
        pts = sorted(t for t in labels if t < brk) + [brk]
        body = []
        for p, q in zip(pts, pts[1:]):
            s, _ = self.parse(p, q, State(st).clear2(), dict(ctx, brk=brk))
            body.append((labels[p], s))
        for t in labels:
            if t >= brk:
                body.append((labels[t], [['break']]))
        x = self.plain(x)
        self.used(out, x)
        out.append(['switch', x, body])
        st.clear2()
        return brk

    def simple(self, out, st_new, base):
        """an arm of ?: : no statements, only a value in ax or on the stack"""
        vals = [v for v in list(st_new.r.values()) + list(st_new.e.values()) + st_new.stack]
        return all(s[0] == 'expr' and contains(vals, s[1]) for s in out)

    def parse(self, a, end, st, ctx, noloop=False):
        out = []
        base = len(st.stack)
        while a < end:
            if a not in self.ins:
                a = min([x for x in self.order if x > a] + [end])
                continue
            i = self.ins[a]
            if a in self.targets:
                self.clear_at_label(st, a)
                if a in self.known and not noloop:
                    out.append(['label', a])
            # do ... while, for (;;)
            back = [s for s in self.targets.get(a, []) if a <= s < end]
            if back and not noloop and ctx.get('start') != a:
                s = max(back)
                after = self.next[s]
                exits = [self.target(x) for x in self.order if a <= x < after and self.target(x) is not None and self.target(x) > s]
                brk = after
                body, st = self.parse(a, after, st, dict(ctx, brk=brk, cont=None, start=a), True)
                c = body.pop()[1] if body and body[-1][0] == 'docond' else None
                if c is None:
                    out.append(['for', [], None, [], body])
                else:
                    out.append(['do', body, c])
                st.clear2()
                a = after
                noloop = False
                continue
            noloop = False
            m = i.mnemonic
            if m == 'jmp' and self.target(a) is not None:
                a = self.jump(a, end, st, ctx, out, base)
                continue
            if self.table(a):
                a = self.search(a, end, st, ctx, out)
                continue
            if m[0] == 'j' and m in CC:
                r = self.compares(a, st)
                if r:
                    x = st.flags[0]
                    a = self.switch(x, r[0], r[1], r[2], end, st, ctx, out)
                    continue
                r = self.indexed(a)
                if r:
                    x = st.flags[0]
                    cs = r[0]
                    if x.k == 'bin' and x.a[0] in '+-' and isc(x.a[2]):
                        k = x.a[2].a[0] * (1 if x.a[0] == '-' else -1)
                        x, cs = x.a[1], [(v + k, t) for v, t in cs]
                    a = self.switch(x, cs, r[1], r[2], end, st, ctx, out)
                    continue
                a = self.branch(a, end, st, ctx, out, base)
                if a is None:
                    return out, st
                continue
            try:
                self.step(a, st, out)
            except Stuck as x:
                out.append(['asm', f'{a:04x} {i.mnemonic} {i.op_str}: {x}'])
            a = self.next[a]
        return out, st

    def clear_at_label(self, st, a):
        if not any(s > a for s in self.targets[a]) and False:
            return
        src = self.targets[a]
        if len(src) == 1 and self.ins[src[0]].mnemonic in CC and self.isjmp(self.next[src[0]]) and self.next[self.next[src[0]]] == a:
            return                                              # only a long conditional jump
        if not (self.livein(a) - {'stack'}):
            st.clear2()

    def search(self, a, end, st, ctx, out):
        d = self.seg.data
        n = self.ins[a].operands[1].imm
        b = self.next[a]
        tab = self.ins[b].operands[1].imm & 0xffff
        c = self.next[self.next[b]]
        x = self.plain(self.get(st, self.ins[c], self.ins[c].operands[1]))
        w = self.ins[c].operands[0].size
        cases = [(struct.unpack_from('<h' if w == 2 else '<i', d, tab + w * k)[0], struct.unpack_from('<H', d, tab + w * n + 2 * k)[0]) for k in range(n)]
        while not self.isjmp(c):
            c = self.next[c]
        dflt = self.target(c)
        j = self.next[c]
        while not self.ins[j].mnemonic == 'jmp':
            j = self.next[j]
        if out and out[-1][0] == 'asg' and same(out[-1][2], x):
            F.temps.add(x.a[1])
            x = out.pop()[3]
        return self.switch(x, cases, dflt, self.next[j], end, st, ctx, out)

    def value(self, st, out):
        """what return gives back, if anything"""
        want = self.ret
        if want is None:
            if not st.fresh:
                x = st.r.get('ax')
                if not (x is not None and out and out[-1][0] == 'expr' and x.k in ('lo', 'call') and contains(x, out[-1][1]) and
                        T.size((proto(out[-1][1].a[0]) or (INT,))[0])) or True:
                    return None
        elif want == VOID:
            return None
        four = T.size(want) == 4 if want else False
        x = self.reg(st, 'ax')
        if 'ax' in st.e and four:
            x = st.e['ax']
        elif four or (want is None and x.k == 'lo' and self.reg(st, 'dx').k == 'hi'):
            x = combine(self.reg(st, 'dx'), x)
        self.used(out, x)
        x = self.plain(x)
        if x.k == 'q':
            return None
        if x.k == 'lo' and x.a[0].k == 'sext':
            x = x.a[0].a[0]
        if x.k == 'sext' and four:
            x = x.a[0]
        return x

    def jump(self, a, end, st, ctx, out, base):
        n, t = self.next[a], self.target(a)
        # while / for: jump to the condition
        depth = len(st.stack)
        t2, o2, s2 = t, [], State(st)
        dead = self.isjmp(self.prev.get(a)) and a not in self.targets
        if a > self.of and not dead and t > a and t < end and t in self.ins and not self.isjmp(t):
            try:
                if self.livein(t) or len(st.stack) > base:
                    t2 = self.tail(t, s2, o2, base)
            except Stuck:
                t2 = t
            loop = [s for s in self.targets.get(n, []) if s >= t2 and s < end and self.ins[s].mnemonic != 'jmp' or
                    s > t2 and s < end and self.isjmp(s)]
            if loop:
                pre = [list(s) for s in o2]
                try:
                    r = self.loopcond(t2, n, end, st)
                except Stuck:
                    r = None
                if r:
                    c, after = r
                    head = out + pre if o2 else out
                    # calls taken back from out by the tail are gone from o2's copy too
                    for s in pre:
                        for q in list(out):
                            if q[0] == 'expr' and contains(s, q[1]):
                                out.remove(q)
                    out += pre
                    bctx = dict(ctx, brk=after, cont=t2, start=n)
                    inc = self.increment(n, t2)
                    if inc is not None:
                        bctx['cont'] = inc
                    st.clear2()
                    body, _ = self.parse(n, inc if inc is not None else t2, State(st), bctx, True)
                    if inc is not None:
                        step, _ = self.parse(inc, t2, State(st), ctx)
                        init = [out.pop()] if out and self.isinit(out[-1], step) else []
                        out.append(['for', init, c, step, body])
                    else:
                        out.append(['while', c, body])
                    st.clear2()
                    return after
        if ctx.get('start') == t and n == end and ctx.get('cont') is None:
            return n                                            # for (;;)
        th = self.thread(t)
        if th == self.epi and not (t == end and end == self.epi and self.ret in (None, VOID) and not st.fresh and not dead and False):
            v = self.value(st, out)
            if dead:
                v = None
                # the jump over an else part that follows a return
                if out and out[-1][0] == 'ret':
                    if n == self.epi:
                        return n
                    out.append(['empty_ret'])
                    out.pop()
                    return n
            out.append(['ret', v])
            return n
        for k, what in (('brk', 'break'), ('cont', 'continue')):
            if ctx.get(k) is not None and (t == ctx[k] or th == self.thread(ctx[k])):
                if len(st.stack) == base:
                    out.append([what])
                    return n
        if t == n:
            return n
        # merged tails
        o3 = []
        try:
            t3 = self.tail(t, st, o3, base) if self.livein(t) or len(st.stack) > base else t
            th = self.thread(t3)
            if o3 or t3 != t:
                for s in o3:
                    for q in list(out):
                        if q[0] == 'expr' and contains(s, q[1]):
                            out.remove(q)
                out += o3
                for k, what in (('brk', 'break'), ('cont', 'continue')):
                    if ctx.get(k) is not None and th == self.thread(ctx[k]):
                        out.append([what])
                        return n
                if th == self.epi:
                    out.append(['ret', self.value(st, out)])
                    return n
                if t3 == n or t3 == end:
                    return n
                t = t3
        except Stuck:
            pass
        # a whole tail shared with other code: repeat it
        p, o4, s4 = t, [], State(st)
        try:
            for _ in range(60):
                if p == self.epi or p not in self.ins:
                    break
                if len(s4.stack) == base and not self.livein(p) and (o4 or s4.fresh or p == t) and (
                        p in (ctx.get('brk'), ctx.get('cont'), end, n) or self.thread(p) in (
                            self.thread(ctx['brk']) if ctx.get('brk') is not None else None, self.thread(ctx['cont']) if ctx.get('cont') is not None else None)):
                    break
                if self.isjmp(p):
                    p = self.target(p)
                    continue
                if self.ins[p].mnemonic[0] == 'j':
                    raise Stuck('')
                self.step(p, s4, o4)
                p = self.next[p]
            else:
                raise Stuck('')
            th = self.thread(p) if p in self.ins else p
            for k, what in (('brk', 'break'), ('cont', 'continue')):
                if ctx.get(k) is not None and th == self.thread(ctx[k]):
                    out += o4 + [[what]]
                    return n
            if th == self.epi:
                out += o4
                out.append(['ret', self.value(s4, out)])
                return n
            if p == end or p == n:
                out += o4
                return n
        except Stuck:
            pass
        self.labels.add(t)
        out.append(['goto', t])
        return n

    def isinit(self, s, step):
        def target(x):
            return x[2] if x[0] == 'asg' else x[1] if x[0] == 'inc' else None
        a = target(s)
        return a is not None and s[0] == 'asg' and s[1] == '=' and any(target(x) is not None and same(target(x), a) for x in step)

    def increment(self, b, t):
        """where the last statement of the loop body [b,t) starts, if it looks like a for's increment"""
        a = t
        p = self.prev[t]
        if self.isjmp(p):
            return None
        # walk back to a place where nothing is pending
        q = p
        for _ in range(14):
            i = self.ins[q]
            if i.mnemonic[0] == 'j' or i.mnemonic in ('lcall', 'call'):
                return None
            if not self.livein(q) and (i.mnemonic in ('inc', 'dec', 'add', 'sub') and i.operands[0].type == MEM and q == p or
                                       q != p and i.mnemonic in ('les', 'mov')):
                s, o = State(), []
                try:
                    x = q
                    while x != t:
                        self.step(x, s, o)
                        x = self.next[x]
                except Stuck:
                    return None
                if len(o) == 1 and o[0][0] in ('inc', 'asg') and (q > b):
                    l = o[0][1] if o[0][0] == 'inc' else o[0][2]
                    if l.k == 'lv' and l.a[0] in ('loc', 'glob') and (o[0][0] == 'inc' or o[0][1] != '=' or contains2(o[0][3], l)):
                        return q
                if len(o) >= 1:
                    return None
            if q in self.targets:
                return None
            q = self.prev[q]
        return None

    def loopcond(self, t, b, end, st):
        """the condition of a loop at t that goes back to b: (condition, address after)"""
        s, o = State(st).clear2(), []
        a = t
        while self.ins[a].mnemonic[0] != 'j':
            self.step(a, s, o)
            a = self.next[a]
        if self.isjmp(a):
            return None
        c, after, other, _ = self.chain(a, s, end, o)
        if any(x[0] != 'expr' or not contains(c, x[1]) for x in o):
            return None
        if other == b:
            return self.negate(c), after
        return None

    def branch(self, a, end, st, ctx, out, base):
        try:
            c, n, x, s1 = self.chain(a, st, end, out)
        except Stuck as e:
            out.append(['asm', f'{a:04x} {self.ins[a].mnemonic} {self.ins[a].op_str}: {e}'])
            return self.next[a]
        self.used(out, c)
        r = self.valuejoin(c, n, x, s1, st, end, out)
        if r is not None:
            return r
        if x == n:
            out.append(['if', c, [['empty']], None])
            return n
        th = self.thread(x)
        if x == ctx.get('start') and n == end and ctx.get('cont') is None:
            out.append(['docond', self.negate(c)])
            return n
        if x > n and x <= end:
            p = self.prev[x]
            e = None
            if self.isjmp(p) and p > n:
                e = self.target(p)
                dead = self.isjmp(self.prev[p]) and p not in self.targets and self.prev[p] >= n
                t = self.thread(e)
                if x < e <= end and (dead or not (t == self.epi and self.returns(p, n)) and e != ctx.get('brk') or e == end and e != self.epi and
                                     e != ctx.get('brk')):
                    pass
                elif dead and e > x:
                    e = end if e > end else e
                else:
                    e = None
            s1 = State(s1)
            if e is not None:
                sa, sb = State(s1), State(st).clear2()
                sb.stack = list(st.stack)
                live = self.livein(e) if e != self.epi else set()
                o1, sa = self.parse(n, p, sa, ctx)
                if live or len(sa.stack) > len(st.stack):
                    tern = len(sa.stack) == len(st.stack) and 'stack' not in live and self.simple(o1, sa, st)
                    o2 = []
                    if tern:
                        o2, sb = self.parse(x, e, sb, ctx)
                    if tern and self.simple(o1, sa, st) and self.simple(o2, sb, st):
                        self.ternary(c, sa, sb, st, live, out)
                        return e
                    # statements in the arms and a shared tail
                    k = len(st.stack)
                    try:
                        q1 = State(sa)
                        t1 = self.tail(e, q1, o1, k)
                        sb = State(st).clear2()
                        sb.stack = list(st.stack)
                        o2, q2 = self.parse(x, t1, sb, ctx)
                        if t1 <= end and len(q1.stack) == len(q2.stack):
                            out.append(['if', c, o1, o2])
                            st.stack = list(q1.stack)
                            st.clear2()
                            return t1
                    except Stuck:
                        pass
                    out.append(['asm', f'arms meet at {e:04x} with {live}'])
                    out.append(['if', c, o1, o2])
                    st.stack = list(sa.stack)
                    return e
                o2, sb = self.parse(x, e, sb, ctx)
                out.append(['if', c, o1, o2])
                st.clear2()
                return e
            o1, sa = self.parse(n, x, s1, ctx)
            out.append(['if', c, o1, None])
            st.clear2()
            return x
        what = 'break' if ctx.get('brk') is not None and th == self.thread(ctx['brk']) else \
            'continue' if ctx.get('cont') is not None and th == self.thread(ctx['cont']) else None
        nc = self.negate(c)
        if what:
            out.append(['if', nc, [[what]], None])
        elif th == self.epi:
            out.append(['if', nc, [['ret', None]], None])
        else:
            self.labels.add(x)
            out.append(['if', nc, [['goto', x]], None])
        st.r, st.e = dict(s1.r), dict(s1.e)
        return n

    def trace(self, a, st):
        """the straight code from a, over its jumps: [(address, state)]"""
        s, o, r = State(st), [], []
        k = len(st.stack)
        for _ in range(24):
            if a not in self.ins:
                break
            r.append((a, State(s)))
            i = self.ins[a]
            if a == self.epi:
                break
            if self.isjmp(a):
                a = self.target(a)
                continue
            if i.mnemonic[0] == 'j':
                break
            try:
                self.step(a, s, o)
            except Exception:
                break
            if not self.simple(o, s, st):
                break
            a = self.next[a]
        return r

    def valuejoin(self, c, n, x, s1, st, end, out):
        """c ? a : b and values of conditions: both ways come together with a value in ax"""
        s1 = State(s1)
        s1.stack = list(st.stack)
        s2 = State(st).clear2()
        s2.stack = list(st.stack)
        u, s = set(F.u), set(F.s)
        ta, tb = self.trace(n, s1), self.trace(x, s2)
        F.u, F.s = u, s
        at = {a: q for a, q in reversed(ta)}
        if x in at:
            return None
        for j, q in tb[1:]:
            if j in at and j != ta[0][0]:
                break
        else:
            return None
        qa = at[j]
        if len(qa.stack) != len(q.stack):
            return None
        b, moved = x, False
        while b != j:
            if self.isjmp(b):
                moved = True
                b = self.next[b]
                break
            b = self.next[b]
        live = self.livein(j)
        if self.thread(j) == self.epi:
            if b != j or not self.isjmp(j) or self.ret == VOID:
                return None
            if 'ax' not in self.wrote(ta, j) or 'ax' not in self.wrote(tb, j):
                return None
            live = {'ax', 'dx'} if self.ret and T.size(self.ret) == 4 else {'ax'}
        elif len(qa.stack) > len(st.stack):
            return None                                         # both arms push: two calls with a shared end
        elif 'stack' in live or not (live & {'ax'}):
            return None
        elif 'ax' not in self.wrote(ta, j) or 'ax' not in self.wrote(tb, j):
            return None
        if b <= n or live - {"ax", "dx", "stack"} or b > end:
            return None
        if self.ins[j].mnemonic == 'add' and self.ins[j].op_str.startswith('sp') or self.ins[j].op_str == 'cx' and self.ins[j].mnemonic == 'pop':
            return None
        self.ternary(c, qa, q, st, live, out)
        return b

    def wrote(self, tr, j):
        r = set()
        for a, _ in tr:
            if a == j:
                break
            for q in self.ins[a].regs_access()[1]:
                m = R16.get(q) or R32.get(q)
                if m:
                    r.add(m)
        return r

    def returns(self, p, n):
        """does the code before the jump at p set ax for a return?"""
        if self.ret == VOID:
            return False
        q = self.prev[p]
        if q < n:
            return False
        i = self.ins[q]
        if self.ret is not None:
            return not (i.mnemonic[0] == 'j' or i.mnemonic in ('cmp', 'test') or i.operands and i.operands[0].type == MEM and i.mnemonic != 'push')
        return bool(i.operands) and i.operands[0].type == REG and i.operands[0].reg in (x86.X86_REG_AX, x86.X86_REG_EAX) and i.mnemonic in ('mov', 'xor')

    def ternary(self, c, sa, sb, st, live, out):
        k = len(st.stack)

        def mix(x, y):
            x, y = self.plain(x), self.plain(y)
            if x.k in ('ds', 'ss') and x.k == y.k:
                return x
            if isc(x, 1) and isc(y, 0):
                return E('bool', c)
            if isc(x, 0) and isc(y, 1):
                return E('bool', self.negate(c))
            return E('cond', c, x, y)
        wa, wb = sa.stack[k:], sb.stack[k:]
        if len(wa) == len(wb) and wa:
            j = 0
            while j < len(wa):
                if j + 1 < len(wa) and wa[j].k in ('hi', 'ds', 'ss', 'fnseg') or j + 1 < len(wa) and wb[j].k in ('hi', 'ds', 'ss', 'fnseg'):
                    e = mix(combine(wa[j], wa[j + 1]), combine(wb[j], wb[j + 1]))
                    st.stack += [hi(e), lo(e)]
                    j += 2
                else:
                    st.stack.append(mix(wa[j], wb[j]))
                    j += 1
        st.clear()
        if 'ax' in live or not wa:
            if 'ax' in sa.e and 'ax' in sb.e:
                st.e['ax'] = mix(sa.e['ax'], sb.e['ax'])
            else:
                a1, b1 = self.reg(sa, 'ax'), self.reg(sb, 'ax')
                if 'dx' in live:
                    e = mix(combine(self.reg(sa, 'dx'), a1), combine(self.reg(sb, 'dx'), b1))
                    st.r['ax'], st.r['dx'] = lo(e), hi(e)
                else:
                    st.r['ax'] = mix(a1, b1)
            st.fresh = True

    # the whole function -------------------------------------------------------
    def body_start(self):
        a = self.of
        n = 0
        while self.ins[a].mnemonic in ('mov', 'nop', 'inc', 'push') and n < 7:
            a = self.next[a]
            n += 1
        while a in self.ins and (self.ins[a].mnemonic == 'push' and self.ins[a].op_str in ('si', 'di') or
                                 self.ins[a].mnemonic == 'sub' and self.ins[a].op_str.startswith('sp')):
            if self.ins[a].mnemonic == 'sub':
                self.frame = self.ins[a].operands[1].imm
            a = self.next[a]
        return a

    def draft(self):
        global F
        F = Fn()
        self.live = {}
        name = self.name = fname(self.sg, self.of)
        self.frame = 0
        p = T.protos.get(name)
        self.ret = p[0] if p and name not in GUESSED else None
        start = self.body_start()
        for _ in range(3):
            size, types, uns = F.size, F.type, solve(F.u, F.s, F.pairs)
            n = Fn()
            n.long, n.words = set(F.long), set(F.words)
            n.size, n.type, n.uns, n.temps = {k: set(v) for k, v in size.items()}, dict(types), set(uns), set(F.temps)
            n.addr = getattr(F, 'addr', set())
            n.arr = dict(F.arr)
            n.oldpairs = (F.u, F.s, F.pairs)
            F = n
            off = 6
            if p:
                for t in (reversed(p[1]) if self.pascal else p[1]):
                    F.type[off] = t
                    off += max(T.size(t), 2)
            self.known = set(self.labels)
            self.labels = set()
            stmts, _ = self.parse(start, self.epi, State(), {})
        def g(k):
            return ('arg', name, k) if isinstance(k, int) and k > 0 else k if not isinstance(k, int) else None
        GU.update({g(k) for k in F.u} - {None})
        GS.update({g(k) for k in F.s} - {None})
        for a, b in F.pairs:                    # what is a local's business is no evidence for a global
            if not (isinstance(a, int) and a < 0 and a in F.uns or isinstance(b, int) and b < 0 and b in F.uns):
                GP.append((g(a), g(b)))
        return stmts

    def fixinit(self, s, top=False):
        """an initialised local is declared where it is set"""
        for b in blocks(s):
            self.fixinit(b)
        for x in [x for x in s if x[0] == 'init'] if not top else []:
            s.remove(x)
            s.insert(0, ['decl', [T.write(F.type[x[1]], vname(x[1])) + f' = {x[2]};']])
            F.type.pop(x[1])
            F.inner = getattr(F, 'inner', set()) | {x[1]}

    def text(self):
        s = self.draft()
        lines = []
        inits = [x for x in s if x[0] == 'init']
        if inits and all(x[0] in ('asg', 'init') for x in s[:s.index(inits[-1])]):
            s = [x for x in s if x[0] != 'init']
        self.fixinit(s, True)
        name = fname(self.sg, self.of)
        body = emit(None, s)
        used = set(re.findall(r'\bv_([0-9a-f]+)\b', '\n'.join(body)))
        locs = {}
        for o in set(list(F.size) + list(F.type)):
            if o < 0 and o not in F.temps and f'{-o:x}' in used and o not in getattr(F, 'inner', ()):
                t = F.type.get(o)
                if t is None:
                    z = F.size.get(o, {2})
                    t = ('ptr', VOID) if 'p' in z else LONG if 4 in z else UINT if o in F.uns else INT if 2 in z else CHAR if 1 in z else INT
                locs[o] = t
        # what is below a switch's temporary was declared in a block after it
        inner = {o: t for o, t in locs.items() if F.temps and o < max(F.temps) and not any(x[1] == o for x in inits)}
        if inner:
            b = s
            while True:
                kids = [k for k in blocks(b) if all(re.search(rf'\bv_{-o:x}\b', '\n'.join(emit(None, k))) for o in inner)]
                rest = [k for k in blocks(b) if k not in kids and any(re.search(rf'\bv_{-o:x}\b', '\n'.join(emit(None, k))) for o in inner)]
                own = [x for x in b if x[0] not in ('if', 'while', 'for', 'do', 'switch') or any(
                    re.search(rf'\bv_{-o:x}\b', rv(y)) for y in x[1:] if isinstance(y, E) for o in inner)]
                if len(kids) != 1 or rest or any(re.search(rf'\bv_{-o:x}\b', '\n'.join(emit(None, [x for x in own if x[0] not in (
                        'if', 'while', 'for', 'do', 'switch')]))) for o in inner) or any(x[0] in ('if', 'while', 'for', 'do', 'switch') for x in own):
                    break
                b = kids[0]
            if b is not s:
                b.insert(0, ['decl', [T.write(inner[o], vname(o)) + ';' for o in sorted(inner, reverse=True)]])
                body = emit(None, s)
                for o in inner:
                    del locs[o]
        p = T.protos.get(name)
        ret = T.write(p[0]) if p else 'void'
        args = [T.write(t, f'a_{o:x}') for o, t in sorted(F.type.items()) if o > 0]
        rs = [x[1] for x in walkst(s) if x[0] == 'ret' and x[1] is not None]
        if (not p or name in GUESSED) and rs:
            sizes = [T.size(tyof(x)) for x in rs]
            ret = T.write(tyof(rs[0])) if max(sizes) == 4 else 'int'
            inferred[name] = tyof(rs[0]) if max(sizes) == 4 else INT
        lines.append(f'/* {self.sg}:{self.of:04x} */')
        if self.pascal is not None:
            args.reverse()
        cc = 'FAR PASCAL ' if self.pascal is not None else 'far '
        lines.append(f'{ret} {cc}{name}({", ".join(args) or "void"})')
        lines.append('{')
        pos = -2
        for o in sorted(set(locs) | {q for q in F.temps if q < 0}, reverse=True):
            if o not in locs:
                pos = o if o < pos else pos
                continue
            t = locs[o]
            n = max(T.size(t), 1)
            if o + n < pos and o in F.arr and F.arr[o][0] == F.arr[o][1] and F.arr[o][0] != n:
                t = {1: CHAR, 2: INT, 4: LONG}.get(F.arr[o][0], t)
                n = T.size(t)
            if o + n < pos and o in F.arr and F.arr[o][0] == n:
                n = (pos - o) // n * n
                t = ('arr', t, n // T.size(t))
            elif o + n < pos and t == CHAR:
                t, n = ('arr', CHAR, pos - o), pos - o
            if o + n < pos:
                lines.append(f'    char pad_{-pos:x}[{pos - o - n}];   /*?? unused */')
            if o + n > pos and pos:
                lines.append(f'    /*?? {vname(o)} overlaps */')
            lines.append('    ' + T.write(t, vname(o)) + (f' = {F.init[o]}' if o in F.init else '') + ';')
            pos = o
        if self.frame and pos > -2 - self.frame:
            lines.append(f'    /*?? {self.frame + 2 + pos} more bytes of locals */')
        for t in F.temps:
            lines.append(f'    /* the compiler\'s temporary for a switch is at {vname(t)} */')
        if len(lines) > 3:
            lines.append('')
        lines += ['    ' + x for x in body]
        # labels for the gotos
        if self.labels - {x[1] for x in walkst(s) if x[0] == 'label'}:
            lines.append('    /*?? labels: ' + ' '.join(f'{x:04x}' for x in sorted(self.labels)) + ' */')
        lines.append('}')
        return '\n'.join(lines)


def contains2(e, l):
    """does an expression have this lvalue in it?"""
    if isinstance(e, E):
        return e.k == 'lv' and same(e.a[:3], l.a[:3]) or any(contains2(a, l) for a in e.a)
    if isinstance(e, (list, tuple)):
        return any(contains2(a, l) for a in e)
    return False


def blocks(s):
    for x in s:
        k = x[0]
        if k == 'if':
            yield x[2]
            if x[3]:
                yield x[3]
        elif k in ('while',):
            yield x[2]
        elif k == 'for':
            yield x[4]
        elif k == 'do':
            yield x[1]
        elif k == 'switch':
            yield from (b for _, b in x[2])


def walkst(s):
    for x in s:
        if not isinstance(x, list):
            continue
        yield x
        for y in x[1:]:
            if isinstance(y, list):
                yield from walkst([z for z in y if isinstance(z, list)])
                for z in y:
                    if isinstance(z, tuple) and len(z) == 2 and isinstance(z[1], list):
                        yield from walkst(z[1])


def clear2(self):
    keep = {k: v for k, v in self.r.items() if k in ('si', 'di') and v.k == 'q'}
    self.clear()
    self.r.update(keep)
    return self


State.clear2 = clear2
PASCAL = set()
GUESSED = set()
inferred = {}


def guess_protos():
    """parameters of the functions the header doesn't have, from what they read"""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)
    md.detail = True
    for sg, of in FUNCS:
        if sg == 1:
            continue
        f = Func(sg, of)
        n = fname(sg, of)
        if f.pascal is not None:
            PASCAL.add(n)
        if n in T.protos:
            continue
        acc = {}
        for a, i in f.ins.items():
            for op in i.operands:
                if op.type == MEM and op.mem.base == x86.X86_REG_BP and not op.mem.index and 6 <= op.mem.disp < 0x80:
                    acc.setdefault(op.mem.disp, set()).add(5 if i.mnemonic == 'les' else 3 if op.size == 4 and i.mnemonic == 'push' else op.size)
        args, off = [], 6
        for o in sorted(acc):
            while off < o:
                args.append(INT)
                off += 2
            if off > o:
                continue
            z = max(acc[o])
            args.append(('ptr', VOID) if z == 5 or z == 3 and 2 not in acc[o] else LONG if z == 4 else INT)
            off += 4 if args[-1] != INT else 2
        if f.pascal is not None:
            while off < 6 + f.pascal:
                args.append(INT)
                off += 2
            args.reverse()
        T.protos[n] = (INT, args)
        GUESSED.add(n)


def best(ts):
    if ts and all(t[0] == 'ptr' for t in ts) and all(t[1] == VOID for t in ts):
        return ts[0]
    ts = [('fn', 'FARPROC') if t[0] == 'fn' else t for t in ts]
    good = [t for t in ts if t[0] == 'struct' or t[0] == 'ptr' and t[1] != VOID] or ts
    return max(good, key=good.count) if good else None


def infer():
    rounds = 3
    for r in range(rounds):
        gsize.clear(), gcoef.clear(), gtype.clear(), votes.clear(), callargs.clear(), GU.clear(), GS.clear(), GP.clear()
        for sg, of in FUNCS:
            if sg == 1:
                continue
            try:
                Func(sg, of).text()
            except Exception as x:
                if r == rounds - 1:
                    print(f'/* {sg}:{of:04x} {type(x).__name__} {x} */')
        for n in GUESSED:
            old = T.protos[n][1]
            lay, off = {}, 6
            for t in (reversed(old) if n in PASCAL else old):
                lay[off] = t
                off += max(T.size(t), 2)
            for (f, o), ts in votes.items():
                b = best(ts)
                if f != n or b is None:
                    continue
                z = max(T.size(b), 2)
                if o in lay and T.size(lay[o]) == 4 and b[0] == 'ptr' or o in lay and lay[o] == INT and (
                        b[0] == 'ptr' and lay.get(o + 2) in (INT, None) or b == ('struct', 'POINT') or b[0] == 'struct') or o not in lay:
                    if o in lay and T.size(lay[o]) == 4 and lay[o][0] == 'ptr' and lay[o][1] != VOID:
                        continue
                    for q in range(o + 2, o + z, 2):
                        lay.pop(q, None)
                    lay[o] = b
            if n not in PASCAL and callargs.get(n):
                for o in [o for o in lay if o >= 6 + 2 * max(callargs[n])]:
                    del lay[o]
                while off < 6 + 2 * max(callargs[n]):
                    if not any(o <= off < o + max(T.size(t), 2) for o, t in lay.items()):
                        lay[off] = INT
                    off += 2
            u = solve(GU, GS, GP)
            for o in lay:
                if lay[o] in (INT, UINT):
                    lay[o] = UINT if ('arg', n, o) in u else INT
            new = [lay[o] for o in sorted(lay)]
            if n in PASCAL:
                new.reverse()
            T.protos[n] = (inferred.get(n) or {'p': ('ptr', VOID), 4: LONG, 2: INT}.get(rethint.get(n), VOID), new)
    u = solve(GU, GS, GP)
    for k in sorted(k for k in u if k[0] == 'fld'):
        print(f'/* unsigned: {k[1]}.{k[2]:x} */')
    for k in sorted(k for k in u if k[0] == 'glob' and (glob_at(k[1]) or [0, 0, INT])[2] == INT):
        print(f'/* unsigned: g_{k[1]:04x} */')
    seen = set()
    for o in sorted(set(gsize) | gles):
        if any(s <= o < e for s, e in seen) or glob_at(o):
            continue
        z = max(gsize.get(o, {2}))
        t = best(gtype.get(o, [])) or (('ptr', VOID) if o in gles else {0: BYTE, 1: BYTE, 2: INT, 4: LONG}.get(z, BYTE))
        if t == INT and ('glob', o) in u:
            t = UINT
        s = T.write(t, f'g_{o:04x}')
        c = gcoef.get(o)
        if o in gles and t[0] != 'ptr':
            s = f'void far *g_{o:04x}'
        if c:
            s += '[]'
        else:
            seen.add((o, o + max(T.size(t), 1)))
        print(('' if gsize.get(o, set()) - {0} or t != BYTE or o in gles else '//') + f'extern {s};' + (f'  /* strides {sorted(c)}, sizes {sorted(gsize.get(o, []))} */' if c else ''))
    for sg, of in FUNCS:
        n = fname(sg, of)
        if n in GUESSED:
            r, a = T.protos[n]
            print(T.write(r) + (' FAR PASCAL ' if n in PASCAL else ' far ') + n + '(' + (', '.join(T.write(x) for x in a) or 'void') + ');')


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    want = []
    for a in sys.argv[1:]:
        if ':' in a:
            s, o = a.split(':')
            want.append((int(s), int(o, 16)))
        elif a.isdigit():
            want += [f for f in FUNCS if f[0] == int(a)]
    guess_protos()
    if sys.argv[1] == 'infer':
        return infer()
    import traceback
    for sg, of in want:
        try:
            print(Func(sg, of).text() + '\n')
        except Exception:
            print(f'/* {sg}:{of:04x} */ /*?? failed: {traceback.format_exc().splitlines()[-1]} */\n')
            if '--trace' in os.environ.get('DRAFT', ''):
                traceback.print_exc()
    if missing:
        print('/* not in ODELL.H:')
        for s, f in sorted(missing.items()):
            print(f'   {s}: ' + ' '.join(f'{o:x}/{z}' for o, z in sorted(f)))
        print('*/')


if __name__ == '__main__':
    main()
