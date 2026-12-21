/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u16 *f0;
    s8 *f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 pe[2];
} Sub;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    void *subA;
    void *subB;
    Sub *sub[3];
} Ent;

typedef struct {
    u8 p0[4];
    Ent *tbl;
    u8 p8[0x31 - 8];
    u8 count;
} G;

typedef struct {
    s32 f0;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

typedef struct {
    u8 p0[4];
    u32 f4;
    u8 p8[0xC];
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
} Hdr;

typedef struct {
    u8 p0[0x20];
    s32 f20;
    u8 p24[4];
    s32 f28;
} Stream;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u16 a;
    u16 b;
    u16 c[3];
} Rec;

typedef struct {
    u8 b[6];
    u16 h1;
    u16 h2;
} Rec2;

extern G *data_021424d4;
extern Pool data_021424d8;
extern s32 data_027e0004;
extern s32 data_021397ec;

void func_020ff7c4(Stream *s, void *dst, s32 n);
void func_020ff758(Stream *s, u32 pos, s32 whence);
void *func_020465f8(s32 size, s32 a, s32 b);
void func_02046384(void *p, s32 v, s32 n);
void func_020fcffc(void);
s32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);

void func_020d3270(Stream *s, Hdr *h, s32 useHeap) {
    u32 off;
    Rec rec;
    Rec2 rec2;
    u16 idx[100];
    u16 a[100];
    u16 b[100];
    u16 c[100][3];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    Ent *e;
    s32 n;
    Sub *p;
    s32 pos;

    func_020ff7c4(s, idx, data_021424d4->count * 2);
    pos = s->f28 - s->f20;
    for (i = 0; i < 100; i++) {
        a[i] = 0xFFFF;
        b[i] = 0xFFFF;
        for (j = 0; j < 3; j++) {
            c[i][j] = 0xFFFF;
        }
    }
    if (useHeap) {
        data_021424d4->tbl = func_020465f8((data_021424d4->count + 1) * 0x20, 3, 4);
        if (data_021424d4->tbl == 0 && (data_027e0004 & 0x40000000)) {
            func_020fcffc();
            t = func_0210415c();
            func_020fcfe4();
            if (t != data_021397ec) {
                func_0203e3a0();
                for (;;) {
                }
            }
        }
    } else {
        data_021424d4->tbl = (Ent *) (data_021424d8.base + data_021424d8.used);
        data_021424d8.used += ((data_021424d4->count + 1) * 0x20 + 3) & ~3;
        if (data_021424d8.used >= data_021424d8.size && (data_027e0004 & 0x40000000)) {
            func_020fcffc();
            t = func_0210415c();
            func_020fcfe4();
            if (t != data_021397ec) {
                func_0203e3a0();
                for (;;) {
                }
            }
        }
    }
    func_02046384(data_021424d4->tbl, 0, (data_021424d4->count + 1) * 0x20);
    for (i = 1; i < data_021424d4->count + 1; i++) {
        func_020ff758(s, h->f4 + idx[i - 1] * 4, 0);
        func_020ff7c4(s, &off, 4);
        func_020ff758(s, off, 0);
        func_020ff7c4(s, &rec, 0x16);
        e     = &data_021424d4->tbl[i];
        e->f0 = rec.f0;
        e->f1 = rec.f1;
        e->f2 = rec.f2;
        e->f4 = rec.f4;
        e->f6 = rec.f6;
        e->f7 = rec.f7;
        e->f8 = rec.f8;
        e->f9 = rec.f9;
        e->fa = rec.fa;
        e->fb = rec.fb;
        a[i]  = rec.a;
        b[i]  = rec.b;
        for (j = 0; j < 3; j++) {
            c[i][j] = rec.c[j];
        }
        e->subA = 0;
        for (k = i - 1; k >= 1; k--) {
            if (a[i] == a[k]) {
                e->subA = data_021424d4->tbl[k].subA;
                break;
            }
        }
        if (e->subA == 0) {
            e->f3 |= 1;
            if (useHeap) {
                e->subA = func_020465f8(0x78, 3, 4);
                if (e->subA == 0 && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            } else {
                e->subA = data_021424d8.base + data_021424d8.used;
                data_021424d8.used += (0x78 + 3) & ~3;
                if (data_021424d8.used >= data_021424d8.size && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            }
            func_020ff758(s, h->f18 + a[i] * 4, 0);
            func_020ff7c4(s, &off, 4);
            func_020ff758(s, off, 0);
            func_020ff7c4(s, e->subA, 0x78);
        }
        e->subB = 0;
        for (k = i - 1; k >= 1; k--) {
            if (b[i] == b[k]) {
                e->subB = data_021424d4->tbl[k].subB;
                break;
            }
        }
        if (e->subB == 0) {
            e->f3 |= 2;
            if (useHeap) {
                e->subB = func_020465f8(0x78, 3, 4);
                if (e->subB == 0 && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            } else {
                e->subB = data_021424d8.base + data_021424d8.used;
                data_021424d8.used += (0x78 + 3) & ~3;
                if (data_021424d8.used >= data_021424d8.size && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            }
            func_020ff758(s, h->f1c + b[i] * 4, 0);
            func_020ff7c4(s, &off, 4);
            func_020ff758(s, off, 0);
            func_020ff7c4(s, e->subB, 0x78);
        }
        for (n = 2; n >= 0; n--) {
            e->sub[n] = 0;
            if (c[i][n] == 0xFFFF) {
                continue;
            }
            for (k = i - 1; k >= 1; k--) {
                for (m = 2; m >= 0; m--) {
                    if (c[i][n] == c[k][m]) {
                        e->sub[n] = data_021424d4->tbl[k].sub[m];
                        m         = 0;
                        k         = 0;
                    }
                }
            }
            if (e->sub[n] != 0) {
                continue;
            }
            e->f3 |= 4 << n;
            func_020ff758(s, h->f14 + c[i][n] * 4, 0);
            func_020ff7c4(s, &off, 4);
            func_020ff758(s, off, 0);
            func_020ff7c4(s, &rec2, 0xA);
            if (useHeap) {
                e->sub[n] = func_020465f8((rec2.b[1] + 1) * 3 + 0x10, 3, 4);
                if (e->sub[n] == 0 && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            } else {
                e->sub[n] = (Sub *) (data_021424d8.base + data_021424d8.used);
                data_021424d8.used += ((rec2.b[1] + 1) * 3 + 0x10 + 3) & ~3;
                if (data_021424d8.used >= data_021424d8.size && (data_027e0004 & 0x40000000)) {
                    func_020fcffc();
                    t = func_0210415c();
                    func_020fcfe4();
                    if (t != data_021397ec) {
                        func_0203e3a0();
                        for (;;) {
                        }
                    }
                }
            }
            p     = e->sub[n];
            p->f8 = rec2.b[0];
            p->f9 = rec2.b[1];
            p->fa = rec2.b[2];
            p->fb = rec2.b[3];
            p->fc = rec2.b[4];
            p->fd = rec2.b[5];
            p->f0 = (u16 *) ((u8 *) p + 0x10);
            p->f4 = (s8 *) (p->f0 + p->f9) + 2;
            func_020ff758(s, h->f20 + rec2.h1 * 4, 0);
            func_020ff7c4(s, &off, 4);
            func_020ff758(s, off, 0);
            func_020ff7c4(s, p->f0, p->f9 * 2);
            p->f0[p->f9] = p->f0[p->f9 - 1] + 1;
            func_020ff758(s, h->f24 + rec2.h2 * 4, 0);
            func_020ff7c4(s, &off, 4);
            func_020ff758(s, off, 0);
            func_020ff7c4(s, p->f4, p->f9);
            p->f4[p->f9] = p->f4[p->f9 - 1];
        }
    }
    func_020ff758(s, pos, 0);
}
