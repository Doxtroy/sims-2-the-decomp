/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
} Ent;

typedef struct {
    Ent *tbl;
    u8 p4[0x32 - 4];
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
    u8 p0[8];
    u32 f8;
    u8 pC[4];
    u32 f10;
} Hdr;

typedef struct {
    u8 p0[0x20];
    s32 f20;
    u8 p24[4];
    s32 f28;
} Stream;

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

void func_020d2f00(Stream *s, Hdr *h, s32 useHeap) {
    u16 idx[100];
    u32 off;
    Ent ent;
    s32 i;
    s32 pos;
    s32 size;
    s32 t;
    Ent *e;
    u16 id;

    func_020ff7c4(s, idx, data_021424d4->count * 2);
    pos = s->f28 - s->f20;
    if (useHeap) {
        data_021424d4->tbl = func_020465f8((data_021424d4->count + 1) * 0x24, 3, 4);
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
        data_021424d8.used += ((data_021424d4->count + 1) * 0x24 + 3) & ~3;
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
    func_02046384(data_021424d4->tbl, 0, (data_021424d4->count + 1) * 0x24);
    for (i = 1; i < data_021424d4->count + 1; i++) {
        e  = &data_021424d4->tbl[i];
        id = idx[i - 1];
        if (id == 0xFFFF) {
            e->f4 = 0;
            e->f5 = 0;
            e->f8 = 0;
            e->f0 = 0;
            continue;
        }
        func_020ff758(s, h->f8 + id * 4, 0);
        func_020ff7c4(s, &off, 4);
        func_020ff758(s, off, 0);
        func_020ff7c4(s, &ent, sizeof(Ent));
        e->f4  = ent.f4;
        e->f5  = ent.f5;
        e->f6  = ent.f6;
        e->f7  = ent.f7;
        e->f8  = ent.f8;
        e->fC  = ent.fC;
        e->f10 = ent.f10;
        e->f14 = ent.f14;
        e->f18 = ent.f18;
        e->f1C = ent.f1C;
        e->f20 = ent.f20;
        e->f21 = ent.f21;
        e->f22 = ent.f22;
        e->f23 = ent.f23;
        func_020ff758(s, h->f10 + *(u16 *) &ent.f0 * 4, 0);
        func_020ff7c4(s, &off, 4);
        func_020ff758(s, off, 0);
        if (e->f5 & 2) {
            size = ((e->f8 + 1) * 2 + 3) & ~3;
            if (useHeap) {
                e->f0 = (u32) func_020465f8(size, 3, 4);
                if (e->f0 == 0 && (data_027e0004 & 0x40000000)) {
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
                e->f0 = (u32) (data_021424d8.base + data_021424d8.used);
                data_021424d8.used += (size + 3) & ~3;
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
            func_020ff7c4(s, (void *) e->f0, size);
            e->f0 = (e->f0 >> 1) | 0x80000000;
        } else {
            size = (e->f8 + 4) & ~3;
            if (useHeap) {
                e->f0 = (u32) func_020465f8(size, 3, 4);
                if (e->f0 == 0 && (data_027e0004 & 0x40000000)) {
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
                e->f0 = (u32) (data_021424d8.base + data_021424d8.used);
                data_021424d8.used += (size + 3) & ~3;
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
            func_020ff7c4(s, (void *) e->f0, size);
        }
    }
    func_020ff758(s, pos, 0);
}
