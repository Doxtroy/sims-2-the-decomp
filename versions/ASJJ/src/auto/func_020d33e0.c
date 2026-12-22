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

extern G *data_02141ff4;
extern Pool data_02141ff8;
extern u8 data_02142024[];
extern s32 data_027e0004;
extern s32 data_021392cc;

void func_020ff2b0(void *s, void *dst, s32 n);
void func_020ff244(void *s, u32 pos, s32 whence);
void *func_0204660c(s32 size, s32 a, s32 b);
void func_020fcae8(void);
s32 func_02103c48(void);
void func_020fcad0(void);
void func_0203e3d4(void);
void func_020d2d5c(void *s, Hdr *h, s32 useHeap);
void func_020d29ec(void *s, Hdr *h, s32 useHeap);
void func_020d2808(void *s, Hdr *h, s32 useHeap);

void func_020d33e0(u16 id, s32 useHeap) {
    Hdr h;
    Rec rec;
    u8 a[64];
    u8 b[64];
    u32 off;
    s32 i;
    s32 t;

    data_02141ff4->id = id;
    func_020ff244(data_02142024, 0, 0);
    func_020ff2b0(data_02142024, &h, 0x28);
    func_020ff244(data_02142024, h.f0 + id * 4, 0);
    func_020ff2b0(data_02142024, &off, 4);
    func_020ff244(data_02142024, off, 0);
    func_020ff2b0(data_02142024, &rec, 0xC);
    data_02141ff4->f2c = rec.b[0];
    data_02141ff4->f2d = rec.b[1];
    data_02141ff4->f2e = rec.b[2];
    data_02141ff4->f2f = rec.b[3];
    data_02141ff4->f30 = rec.b[4];
    data_02141ff4->f31 = rec.b[5];
    data_02141ff4->f32 = rec.b[6];
    data_02141ff4->f33 = rec.b[7];
    data_02141ff4->f24 = rec.h;
    data_02141ff4->f26 = rec.c;
    data_02141ff4->f27 = rec.d;
    data_02141ff4->f38 = 0x80;
    data_02141ff4->f3a = 0;
    data_02141ff4->f39 = 0;
    if (data_02141ff4->f31 > 100) {
        data_02141ff4->f31 = 100;
    }
    if (data_02141ff4->f32 > 100) {
        data_02141ff4->f32 = 100;
    }
    if (data_02141ff4->f26 > 64) {
        data_02141ff4->f26 = 64;
    }
    func_020ff2b0(data_02142024, a, data_02141ff4->f26);
    func_020ff2b0(data_02142024, b, data_02141ff4->f26);
    for (i = 0; i < data_02141ff4->f26; i++) {
        data_02141ff4->ent[i].f2 = a[i];
        data_02141ff4->ent[i].f3 = b[i];
    }
    if (useHeap) {
        data_02141ff4->f8 = func_0204660c(data_02141ff4->f30, 3, 4);
        if (data_02141ff4->f8 == 0 && (data_027e0004 & 0x40000000)) {
            func_020fcae8();
            t = func_02103c48();
            func_020fcad0();
            if (t != data_021392cc) {
                func_0203e3d4();
                for (;;) {
                }
            }
        }
    } else {
        data_02141ff4->f8 = data_02141ff8.base + data_02141ff8.used;
        data_02141ff8.used += (data_02141ff4->f30 + 3) & ~3;
        if (data_02141ff8.used >= data_02141ff8.size && (data_027e0004 & 0x40000000)) {
            func_020fcae8();
            t = func_02103c48();
            func_020fcad0();
            if (t != data_021392cc) {
                func_0203e3d4();
                for (;;) {
                }
            }
        }
    }
    func_020ff2b0(data_02142024, data_02141ff4->f8, data_02141ff4->f30);
    func_020d2d5c(data_02142024, &h, useHeap);
    func_020d29ec(data_02142024, &h, useHeap);
    func_020d2808(data_02142024, &h, useHeap);
    if (data_027e0004 & 0x40000000) {
        func_020fcae8();
        t = func_02103c48();
        func_020fcad0();
        if (t != data_021392cc) {
            func_0203e3d4();
            for (;;) {
            }
        }
    }
}
