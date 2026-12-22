"""Just enough C declarations for draft.py: sizes and types from WINDOWS.H and decomp/match/ODELL.H.

A type is ('int', size, signed), ('ptr', T), ('arr', T, n), ('struct', name), ('fn', name) or ('void',).
"""
import re

INT, UINT = ('int', 2, True), ('int', 2, False)
LONG, ULONG = ('int', 4, True), ('int', 4, False)
CHAR, BYTE, VOID = ('int', 1, True), ('int', 1, False), ('void',)
BASE = {'int': INT, 'short': INT, 'unsigned': UINT, 'unsigned int': UINT, 'long': LONG, 'unsigned long': ULONG,
        'char': CHAR, 'unsigned char': BYTE, 'void': VOID, 'unsigned short': UINT, 'signed char': CHAR,
        'signed long': LONG}
NOISE = r'\b(huge|_huge|HUGE|_HUGE|far|FAR|_far|__far|const|WINAPI|CALLBACK|_cdecl|_FAR|_RTLENTRY|extern|near|NEAR|PASCAL|_FARFUNC|_CType)\b'


class Types:
    def __init__(self):
        self.named = dict(BASE)
        self.structs = {}                     # name -> (size, [(off, name, type)])
        self.protos = {}                      # name -> (return type, [arg types])
        self.vars = {}                        # name -> (offset, type)
        for h in ('HGLOBAL', 'HLOCAL', 'GLOBALHANDLE', 'LOCALHANDLE', 'HANDLE'):
            self.named[h] = UINT
        self.consts = {}                      # #define NAME number

    def size(self, t):
        k = t[0]
        return t[1] if k == 'int' else 4 if k in ('ptr', 'fn') else self.size(t[1]) * t[2] if k == 'arr' else \
            self.structs.get(t[1], (0, []))[0] if k == 'struct' else 0

    def base(self, s):
        fwd = 'struct' in s.split()
        s = ' '.join(re.sub(r'\bstruct\b', '', s).split())
        if s in self.named:
            return self.named[s]
        if s in self.structs:
            return ('struct', s)
        if s.startswith('H') and s.isupper():
            return UINT
        if fwd and s:                         # defined further on: only ever pointed to
            return ('struct', s)
        return None

    def declarator(self, base, d):
        """name and type of one declarator like '*p', 'a[3][3]', '(*f)()'"""
        d = d.strip()
        if '(' in d:
            m = re.search(r'\(\s*\*\s*(\w*)', d)
            return (m.group(1) if m else ''), ('fn', 'FARPROC')
        t = base
        while d.startswith('*'):
            t, d = ('ptr', t), d[1:].strip()
        m = re.match(r'(\w*)\s*((?:\[[^\]]*\]\s*)*)$', d)
        if not m:
            return None, None
        for n in reversed(re.findall(r'\[([^\]]*)\]', m.group(2))):
            t = ('arr', t, self.count(n))
        return m.group(1), t

    def count(self, n):
        n = re.sub(r'\b[A-Za-z_]\w*', lambda m: str(self.consts.get(m.group(0), 1)), n)
        return eval(n, {}) if re.fullmatch(r'[\dxa-f+*() ]+', n) else 1

    def decl(self, s):
        """[(name, type)] of 'int a, *b[3]'"""
        s = re.sub(NOISE, ' ', s).strip()
        m = re.match(r'((?:struct\s+)?(?:(?:unsigned|signed)\s+)?(?:long|int|short|char)\b|unsigned\b|(?:struct\s+)?\w+)(.*)$', s, re.S)
        if not m:
            return []
        b = self.base(m.group(1))
        if b is None:
            return []
        return [self.declarator(b, d) for d in (m.group(2).split(',') if m.group(2).strip() else [''])]

    def load(self, text):
        text = re.sub(r'/\* ([0-9a-f]{4}) \*/', r'@\1@', text)
        text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        text = re.sub(r'//.*', '', text)
        for m in re.finditer(r'^\s*#\s*define\s+(\w+)\s+(0x[0-9a-fA-F]+|\d+)\s*$', text, re.M):
            self.consts[m.group(1)] = int(m.group(2), 0)
        text = re.sub(r'\w+\s*\(\s*CALLBACK\s*\*\s*(\w+)\)\s*\([^)]+\)', r'FARPROC \1', text)
        text = re.sub(r'^\s*#\s*define\s+(\w+)\s+(0x[0-9a-fA-F]+|\d+)\s*$', '', text, flags=re.M)
        text = re.sub(r'^\s*#(?:[^\n\\]|\\\n|\\.)*', '', text, flags=re.M)
        text = re.sub(r'extern\s+"C"\s*{', '', text)
        text = re.sub(r'DECLARE_HANDLE(?:32)?\((\w+)\)\s*;', r'typedef unsigned \1;', text)
        text = re.sub(r'typedef const void NEAR\*\s*HGDIOBJ;', 'typedef unsigned HGDIOBJ;', text)
        p = 0
        while p < len(text):
            m = re.compile(r'\s*(@[0-9a-f]{4}@)?\s*').match(text, p)
            p = m.end()
            s = re.compile(r'(typedef\s+)?struct\s*(\w*)\s*{').match(text, p)
            if s:
                e = text.index('}', s.end())
                depth = text[s.end():e].count('{')
                while depth:
                    e = text.index('}', e + 1)
                    depth -= 1
                f = text.index(';', e)
                fields, off = [], 0
                for line in text[s.end():e].split(';'):
                    for n, t in self.decl(line) if line.strip() else []:
                        if t:
                            fields.append((off, n, t))
                            off += self.size(t)
                names = [x.strip() for x in re.sub(NOISE, ' ', text[e + 1:f]).split(',')]
                main = next((x for x in names if x and '*' not in x), None) or s.group(2)
                self.structs[main] = (off, fields)
                for x in names:
                    if x.startswith('*'):
                        self.named[x[1:].strip()] = ('ptr', ('struct', main))
                    elif x and x != main:
                        self.named[x] = ('struct', main)
                if s.group(2):
                    self.named.setdefault(s.group(2), ('struct', main))
                p = f + 1
                continue
            e = text.find(';', p)
            if e < 0:
                break
            s = text[p:e]
            p = e + 1
            at = re.compile(r'[ \t]*@([0-9a-f]{4})@').match(text, p)
            if at:
                p = at.end()
            if s.startswith('typedef'):
                for n, t in self.decl(s[7:]):
                    if n:
                        self.named.setdefault(n, t)
                continue
            m = re.match(r'(.*?)(\w+)\s*\((.*)\)\s*$', s, re.S)
            if m and '*)' not in s.replace(' ', '').split('(')[0]:
                r = self.decl(m.group(1) + ' x')
                args, ok = [], True
                body = m.group(3)
                while '(' in body and re.search(r'\([^()]*\)', body):
                    body = re.sub(r'\(\s*FAR\s*\*\s*\w*\s*\)\s*\([^()]*\)|\([^()]*\)', '*', body)
                for a in body.split(','):
                    a = a.strip()
                    if a in ('void', '', '...', 'VOID'):
                        continue
                    d = self.decl(a)
                    if not d or not d[0][1]:
                        ok = False
                        break
                    args.append(d[0][1] if d[0][1][0] != 'arr' else ('ptr', d[0][1][1]))
                if ok and r and r[0][1]:
                    self.protos.setdefault(m.group(2), (r[0][1], args))
                continue
            for n, t in self.decl(s):
                if n:
                    a = int(at.group(1), 16) if at else int(n[2:], 16) if re.fullmatch(r'g_[0-9a-f]{4}', n) else None
                    if a is not None and t:
                        self.vars[n] = (a, t)

    def write(self, t, name=''):
        """C text declaring name with type t"""
        k = t[0]
        if k == 'arr':
            dims = ''
            while t[0] == 'arr':
                dims += f'[{t[2]}]'
                t = t[1]
            return self.write(t, name + dims)
        if k == 'ptr':
            return self.write(t[1], 'far *' + name)
        if k == 'fn':
            return ('FARPROC ' + name).strip()
        s = t[1] if k == 'struct' else 'void' if k == 'void' else \
            {INT: 'int', UINT: 'unsigned', LONG: 'long', ULONG: 'unsigned long', CHAR: 'char', BYTE: 'unsigned char'}[t]
        return (s + ' ' + name).strip()
