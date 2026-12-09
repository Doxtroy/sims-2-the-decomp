/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0;
    u8 p1;
    u8 f2;
    u8 f3;
    u8 p4[0x24 - 4];
} Ent;

typedef struct {
    u8 p0[8];
    void *f8;
    u8 pC[0x20 - 0xC];
    u16 id;
    u8 p22[2];
    u16 f24;
    u8 f26;
    u8 f27;
    u8 f28[4];
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 p34[4];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 p3b[5];
    Ent ent[64];
} G;

typedef struct {
    s32 f0;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

typedef struct {
    u32 f0;
    u8 p4[0x28 - 4];
} Hdr;

typedef struct {
    u8 b[8];
    u16 h;
    u8 c;
    u8 d;
} Rec;

extern G *data_021424d4;
extern Pool data_021424d8;
extern u8 data_02142504[];
extern s32 data_027e0004;
extern s32 data_021397ec;

void func_020ff7c4(void *s, void *dst, s32 n);
void func_020ff758(void *s, u32 pos, s32 whence);
void *func_020465f8(s32 size, s32 a, s32 b);
void func_020fcffc(void);
s32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);
void func_020d3270(void *s, Hdr *h, s32 useHeap);
void func_020d2f00(void *s, Hdr *h, s32 useHeap);
void func_020d2d1c(void *s, Hdr *h, s32 useHeap);

void func_020d38f4(u16 id, s32 useHeap) {
    Hdr h;
    Rec rec;
    u8 a[64];
    u8 b[64];
    u32 off;
    s32 i;
    s32 t;

    data_021424d4->id = id;
    func_020ff758(data_02142504, 0, 0);
    func_020ff7c4(data_02142504, &h, 0x28);
    func_020ff758(data_02142504, h.f0 + id * 4, 0);
    func_020ff7c4(data_02142504, &off, 4);
    func_020ff758(data_02142504, off, 0);
    func_020ff7c4(data_02142504, &rec, 0xC);
    data_021424d4->f2c = rec.b[0];
    data_021424d4->f2d = rec.b[1];
    data_021424d4->f2e = rec.b[2];
    data_021424d4->f2f = rec.b[3];
    data_021424d4->f30 = rec.b[4];
    data_021424d4->f31 = rec.b[5];
    data_021424d4->f32 = rec.b[6];
    data_021424d4->f33 = rec.b[7];
    data_021424d4->f24 = rec.h;
    data_021424d4->f26 = rec.c;
    data_021424d4->f27 = rec.d;
    data_021424d4->f38 = 0x80;
    data_021424d4->f3a = 0;
    data_021424d4->f39 = 0;
    if (data_021424d4->f31 > 100) {
        data_021424d4->f31 = 100;
    }
    if (data_021424d4->f32 > 100) {
        data_021424d4->f32 = 100;
    }
    if (data_021424d4->f26 > 64) {
        data_021424d4->f26 = 64;
    }
    func_020ff7c4(data_02142504, a, data_021424d4->f26);
    func_020ff7c4(data_02142504, b, data_021424d4->f26);
    for (i = 0; i < data_021424d4->f26; i++) {
        data_021424d4->ent[i].f2 = a[i];
        data_021424d4->ent[i].f3 = b[i];
    }
    if (useHeap) {
        data_021424d4->f8 = func_020465f8(data_021424d4->f30, 3, 4);
        if (data_021424d4->f8 == 0 && (data_027e0004 & 0x40000000)) {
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
        data_021424d4->f8 = data_021424d8.base + data_021424d8.used;
        data_021424d8.used += (data_021424d4->f30 + 3) & ~3;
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
    func_020ff7c4(data_02142504, data_021424d4->f8, data_021424d4->f30);
    func_020d3270(data_02142504, &h, useHeap);
    func_020d2f00(data_02142504, &h, useHeap);
    func_020d2d1c(data_02142504, &h, useHeap);
    if (data_027e0004 & 0x40000000) {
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
