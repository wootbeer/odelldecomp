/* ne.c: reads ODELL.EXE and its resource DLLs, which are 16-bit Windows programs (NE), and gives the port their
 * resources. Nothing from them is in the repository. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "ne.h"

enum { MODULES = 7 };

static struct {
    const char *name, *sha1;
    uint8_t *d;
    size_t size;
} mod[MODULES] = {
    {"ODELL.EXE", "dba760b81c789a7ece7a58c1bf13c6b6262ad273", NULL, 0},
    {"IMGRES.DLL", "522b46aa2dcc2a5b103ab342d0fd1404c115a4e3", NULL, 0},
    {"FISHRES.DLL", "56142514c77e235e474b69d49864237cff3e0956", NULL, 0},
    {"DATARES.DLL", "7e51ec1fb2d7336f634f6c0738597e9f49488e7d", NULL, 0},
    {"PNTRES.DLL", "9f5e332539558ec45fcabec40ae3bdfe32ab8c5a", NULL, 0},
    {"ATTRES.DLL", "4b4cf07a5bfc50e64e2d7054529df3d8e0626063", NULL, 0},
    {"INFORES.DLL", "e209f93cecd1c7bf139c9c2137346687a18230a1", NULL, 0},
};

/* --- SHA-1 --------------------------------------------------------------------------------- */

#define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

void sha1(const uint8_t *data, size_t len, uint8_t out[20])
{
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    size_t total = (len + 9 + 63) / 64 * 64, off;
    uint8_t *buf = (uint8_t *)calloc(1, total);
    uint64_t bits = (uint64_t)len * 8;
    int i, k;

    if (!buf) {
        memset(out, 0, 20);
        return;
    }
    memcpy(buf, data, len);
    buf[len] = 0x80;
    for (k = 0; k < 8; k++)
        buf[total - 1 - k] = (uint8_t)(bits >> (8 * k));
    for (off = 0; off < total; off += 64) {
        const uint8_t *block = buf + off;
        uint32_t w[80], a, b, c, d, e, t, f, kk;

        for (k = 0; k < 16; k++)
            w[k] = (uint32_t)block[4 * k] << 24 | (uint32_t)block[4 * k + 1] << 16 |
                   (uint32_t)block[4 * k + 2] << 8 | block[4 * k + 3];
        for (; k < 80; k++)
            w[k] = ROL(w[k - 3] ^ w[k - 8] ^ w[k - 14] ^ w[k - 16], 1);
        a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (k = 0; k < 80; k++) {
            if (k < 20)
                f = (b & c) | (~b & d), kk = 0x5A827999;
            else if (k < 40)
                f = b ^ c ^ d, kk = 0x6ED9EBA1;
            else if (k < 60)
                f = (b & c) | (b & d) | (c & d), kk = 0x8F1BBCDC;
            else
                f = b ^ c ^ d, kk = 0xCA62C1D6;
            t = ROL(a, 5) + f + e + kk + w[k];
            e = d, d = c, c = ROL(b, 30), b = a, a = t;
        }
        h[0] += a, h[1] += b, h[2] += c, h[3] += d, h[4] += e;
    }
    free(buf);
    for (i = 0; i < 5; i++)
        for (k = 0; k < 4; k++)
            out[4 * i + k] = (uint8_t)(h[i] >> (24 - 8 * k));
}

/* --- NE ------------------------------------------------------------------------------------ */

static uint32_t u32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t u16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }

/* the file in upper or lower case */
static uint8_t *load(const char *dir, const char *name, size_t *size)
{
    char path[1200];
    uint8_t *d;
    int i;

    for (i = 0; i < 2; i++) {
        char *c;
        size_t n = (size_t)snprintf(path, sizeof path, "%s/", dir);
        snprintf(path + n, sizeof path - n, "%s", name);
        for (c = path + n; i && *c; c++)
            *c = (char)tolower((unsigned char)*c);
        d = (uint8_t *)SDL_LoadFile(path, size);
        if (d)
            return d;
    }
    return NULL;
}

int ne_open_all(const char *dir, char *err, size_t errlen)
{
    int m, i;

    for (m = 0; m < MODULES; m++) {
        uint8_t digest[20];
        char hex[41];

        mod[m].d = load(dir, mod[m].name, &mod[m].size);
        if (!mod[m].d) {
            snprintf(err, errlen, "%s was not found in %s", mod[m].name, dir);
            return 1;
        }
        sha1(mod[m].d, mod[m].size, digest);
        for (i = 0; i < 20; i++)
            snprintf(hex + 2 * i, 3, "%02x", digest[i]);
        if (strcmp(hex, mod[m].sha1) != 0) {
            snprintf(err, errlen, "%s is not the version this port knows (SHA-1 %s)", mod[m].name, hex);
            return 1;
        }
    }
    return 0;
}

int ne_module(const char *name)
{
    int m;

    for (m = 0; m < MODULES; m++)
        if (!SDL_strcasecmp(name, mod[m].name))
            return m;
    return -1;
}

/* does a type or name entry of the resource table (a number with the top bit set, or a string) fit id? */
static int is(const uint8_t *table, unsigned entry, const char *id)
{
    size_t n;

    if ((uintptr_t)id < 0x10000)
        return entry == (0x8000 | (unsigned)(uintptr_t)id);
    if (entry & 0x8000) {
        /* ODELL.EXE numbers its own types; its name table says which is which */
        static const char *const own[] = {"IMAGE", "PALETTE", "SOUND", "TEXT"};
        unsigned t = (entry & 0x7fff) - 0x7f01;
        return t < 4 && !SDL_strcasecmp(id, own[t]);
    }
    n = strlen(id);
    return table[entry] == n && !SDL_strncasecmp((const char *)table + entry + 1, id, n);
}

const uint8_t *ne_resource(int m, const char *type, const char *name, uint32_t *size)
{
    const uint8_t *d, *ne, *table, *p;

    if (m < 0 || m >= MODULES || !mod[m].d)
        return NULL;
    d = mod[m].d;
    ne = d + u32(d + 0x3c);
    table = ne + u16(ne + 0x24);
    for (p = table + 2; u16(p);) {
        int n = u16(p + 2), fits = is(table, u16(p), type);

        for (p += 8; n > 0; n--, p += 12)
            if (fits && is(table, u16(p + 6), name)) {
                size_t at = (size_t)u16(p) << u16(table), len = (size_t)u16(p + 2) << u16(table);
                if (at + len > mod[m].size)
                    return NULL;
                if (size)
                    *size = (uint32_t)len;
                return d + at;
            }
    }
    return NULL;
}

int ne_string(int m, unsigned id, char *buf, int n)
{
    uint32_t size;
    const uint8_t *p = ne_resource(m, (const char *)6, (const char *)(uintptr_t)(id / 16 + 1), &size);
    unsigned i;
    int len;

    if (n > 0)
        buf[0] = 0;
    if (!p || n <= 0)
        return 0;
    for (i = 0; i < id % 16; i++)
        p += 1 + p[0];
    len = p[0] < n - 1 ? p[0] : n - 1;
    memcpy(buf, p + 1, (size_t)len);
    buf[len] = 0;
    return len;
}

int exe_string(unsigned id, char *buf, int n) { return ne_string(0, id, buf, n); }

/* --- to Win32's formats -------------------------------------------------------------------- */

typedef struct {
    uint32_t *words;            /* aligned, as Win32 wants the items */
    size_t len;
} Out;

static void put16(Out *o, unsigned v)
{
    uint8_t *b = (uint8_t *)o->words + o->len;
    b[0] = (uint8_t)v;
    b[1] = (uint8_t)(v >> 8);
    o->len += 2;
}

static void put32(Out *o, uint32_t v)
{
    put16(o, v & 0xffff);
    put16(o, v >> 16);
}

static const uint8_t *put_text(Out *o, const uint8_t *p)
{
    while (*p)
        put16(o, *p++);
    put16(o, 0);
    return p + 1;
}

static const uint8_t *put_text_or_id(Out *o, const uint8_t *p)
{
    if (*p != 0xff)
        return put_text(o, p);
    put16(o, 0xffff);
    put16(o, u16(p + 1));
    return p + 3;
}

static void dialog(Out *o, const uint8_t *p)
{
    uint32_t style = u32(p);
    int n = p[4], i;

    put32(o, style);
    put32(o, 0);
    put16(o, (unsigned)n);
    for (i = 0; i < 4; i++)
        put16(o, u16(p + 5 + 2 * i));
    p = put_text_or_id(o, p + 13);      /* menu */
    p = put_text_or_id(o, p);           /* class */
    p = put_text(o, p);
    if (style & 0x40) {                 /* DS_SETFONT */
        put16(o, u16(p));
        p = put_text(o, p + 2);
    }
    for (i = 0; i < n; i++) {
        int k;
        while (o->len & 3)
            put16(o, 0);
        put32(o, u32(p + 10));
        put32(o, 0);
        for (k = 0; k < 5; k++)
            put16(o, u16(p + 2 * k));
        p += 14;
        if (*p & 0x80) {
            put16(o, 0xffff);
            put16(o, *p++);
        } else
            p = put_text(o, p);
        p = put_text_or_id(o, p);
        p += 1 + *p;                    /* creation data: none is used */
        put16(o, 0);
    }
}

static const uint8_t *menu(Out *o, const uint8_t *p)
{
    unsigned flags;

    do {
        flags = u16(p);
        put16(o, flags);
        p += 2;
        if (flags & 0x10)               /* MF_POPUP */
            p = menu(o, put_text(o, p));
        else {
            put16(o, u16(p));
            p = put_text(o, p + 2);
        }
    } while (!(flags & 0x80));          /* MF_END */
    return p;
}

const void *exe_resource(const char *type, const char *name, uint32_t *size)
{
    static struct { const uint8_t *from; Out out; } done[32];
    static int ndone;
    uint32_t len;
    const uint8_t *p = ne_resource(0, type, name, &len);
    int i;

    if (!p || (type != (const char *)4 && type != (const char *)5)) {
        if (p)
            *size = len;
        return p;
    }
    for (i = 0; i < ndone && done[i].from != p; i++)
        ;
    if (i == ndone) {
        Out *o = &done[i].out;
        if (ndone == 32)
            return NULL;
        ndone++;
        done[i].from = p;
        o->words = (uint32_t *)calloc(len, 8);
        if (type == (const char *)5)
            dialog(o, p);
        else {
            put32(o, 0);
            menu(o, p + 4 + u16(p + 2));
        }
    }
    *size = (uint32_t)done[i].out.len;
    return done[i].out.words;
}
