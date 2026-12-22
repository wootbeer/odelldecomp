"""Reader for the .OBJ files Borland C++ writes (Intel OMF, 16-bit)."""
import struct


class Obj:
    """segs: name -> bytearray; pubs: name -> (segment name, offset);
    fixups: segment name -> {offset: (location kind, self-relative, target, displacement)}
    target: ('ext', name) or ('seg', segment name)"""

    def __init__(self, path):
        d = open(path, 'rb').read()
        self.segs, self.pubs, self.fixups = {}, {}, {}
        names, order, groups, exts = [''], [None], [None], [None]
        threads = {}
        p, last = 0, None

        def idx(q):
            return (d[q], q + 1) if d[q] < 0x80 else (((d[q] & 0x7f) << 8) | d[q + 1], q + 2)
        while p < len(d):
            t, n = struct.unpack_from('<BH', d, p)
            q, end = p + 3, p + 2 + n
            if t == 0x96:                                       # LNAMES
                while q < end:
                    names.append(d[q + 1:q + 1 + d[q]].decode('latin-1'))
                    q += 1 + d[q]
            elif t == 0x98:                                     # SEGDEF
                a = d[q]
                q += 1
                if a >> 5 == 0:
                    q += 3
                ln = struct.unpack_from('<H', d, q)[0]
                if a & 2:
                    ln = 0x10000
                ni, q = idx(q + 2)
                order.append(names[ni])
                self.segs[names[ni]] = bytearray(ln)
                self.fixups[names[ni]] = {}
            elif t == 0x9a:                                     # GRPDEF
                gi, q = idx(q)
                groups.append(names[gi])
            elif t in (0x8c, 0xb4):                             # EXTDEF, LEXTDEF
                while q < end:
                    nm = d[q + 1:q + 1 + d[q]].decode('latin-1')
                    _, q = idx(q + 1 + d[q])
                    exts.append(nm)
            elif t == 0xb0:                                     # COMDEF
                while q < end:
                    nm = d[q + 1:q + 1 + d[q]].decode('latin-1')
                    _, q = idx(q + 1 + d[q])
                    kind = d[q]
                    q += 1
                    for _ in range(2 if kind == 0x61 else 1):
                        q += {0x81: 3, 0x84: 4, 0x88: 5}.get(d[q], 1)
                    exts.append(nm)
            elif t in (0x90, 0xb6):                             # PUBDEF, LPUBDEF
                gi, q = idx(q)
                si, q = idx(q)
                if not si:
                    q += 2
                while q < end:
                    nm = d[q + 1:q + 1 + d[q]].decode('latin-1')
                    q += 1 + d[q]
                    of = struct.unpack_from('<H', d, q)[0]
                    _, q = idx(q + 2)
                    self.pubs[nm] = (order[si], of)
            elif t == 0xa0:                                     # LEDATA
                si, q = idx(q)
                of = struct.unpack_from('<H', d, q)[0]
                self.segs[order[si]][of:of + end - q - 2] = d[q + 2:end]
                last = (order[si], of)
            elif t == 0xa2:                                     # LIDATA
                si, q = idx(q)
                of = struct.unpack_from('<H', d, q)[0]

                def block(q):
                    rep, cnt = struct.unpack_from('<HH', d, q)
                    q += 4
                    out = b''
                    if cnt:
                        for _ in range(cnt):
                            b, q = block(q)
                            out += b
                    else:
                        out, q = d[q + 1:q + 1 + d[q]], q + 1 + d[q]
                    return out * rep, q
                q += 2
                o = of
                while q < end:
                    b, q = block(q)
                    self.segs[order[si]][o:o + len(b)] = b
                    o += len(b)
                last = (order[si], of)
            elif t == 0x9c:                                     # FIXUPP
                while q < end:
                    b = d[q]
                    if not b & 0x80:                            # THREAD
                        q += 1
                        method = b >> 2 & 7
                        if not b & 0x40 or method < 3:
                            i, q = idx(q)
                        else:
                            i = 0
                        threads[(b >> 6 & 1, b & 3)] = (method & (7 if b & 0x40 else 3), i)
                        continue
                    of = (b & 3) << 8 | d[q + 1]
                    loc, rel = b >> 2 & 15, not b & 0x40
                    fix = d[q + 2]
                    q += 3
                    if not fix & 0x80 and fix >> 4 & 7 < 3:
                        _, q = idx(q)
                    if fix & 8:
                        m, i = threads[(0, fix & 3)]
                    else:
                        m = fix & 3
                        i, q = idx(q)
                    disp = 0
                    if not fix & 4:
                        disp = struct.unpack_from('<H', d, q)[0]
                        q += 2
                    tgt = ('seg', order[i]) if m == 0 else ('grp', groups[i]) if m == 1 else ('ext', exts[i])
                    self.fixups[last[0]][last[1] + of] = (loc, rel, tgt, disp)
            p += 3 + n
