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

extern G *data_02142394;
extern Pool data_02142398;
extern u8 data_021423c4[];
extern s32 data_027e0004;
extern s32 data_021396ac;

void func_020ff688(void *s, void *dst, s32 n);
void func_020ff61c(void *s, u32 pos, s32 whence);
void *func_02046580(s32 size, s32 a, s32 b);
void func_020fcec0(void);
s32 func_02104020(void);
void func_020fcea8(void);
void func_0203e328(void);
void func_020d3134(void *s, Hdr *h, s32 useHeap);
void func_020d2dc4(void *s, Hdr *h, s32 useHeap);
void func_020d2be0(void *s, Hdr *h, s32 useHeap);

void func_020d37b8(u16 id, s32 useHeap) {
    Hdr h;
    Rec rec;
    u8 a[64];
    u8 b[64];
    u32 off;
    s32 i;
    s32 t;

    data_02142394->id = id;
    func_020ff61c(data_021423c4, 0, 0);
    func_020ff688(data_021423c4, &h, 0x28);
    func_020ff61c(data_021423c4, h.f0 + id * 4, 0);
    func_020ff688(data_021423c4, &off, 4);
    func_020ff61c(data_021423c4, off, 0);
    func_020ff688(data_021423c4, &rec, 0xC);
    data_02142394->f2c = rec.b[0];
    data_02142394->f2d = rec.b[1];
    data_02142394->f2e = rec.b[2];
    data_02142394->f2f = rec.b[3];
    data_02142394->f30 = rec.b[4];
    data_02142394->f31 = rec.b[5];
    data_02142394->f32 = rec.b[6];
    data_02142394->f33 = rec.b[7];
    data_02142394->f24 = rec.h;
    data_02142394->f26 = rec.c;
    data_02142394->f27 = rec.d;
    data_02142394->f38 = 0x80;
    data_02142394->f3a = 0;
    data_02142394->f39 = 0;
    if (data_02142394->f31 > 100) {
        data_02142394->f31 = 100;
    }
    if (data_02142394->f32 > 100) {
        data_02142394->f32 = 100;
    }
    if (data_02142394->f26 > 64) {
        data_02142394->f26 = 64;
    }
    func_020ff688(data_021423c4, a, data_02142394->f26);
    func_020ff688(data_021423c4, b, data_02142394->f26);
    for (i = 0; i < data_02142394->f26; i++) {
        data_02142394->ent[i].f2 = a[i];
        data_02142394->ent[i].f3 = b[i];
    }
    if (useHeap) {
        data_02142394->f8 = func_02046580(data_02142394->f30, 3, 4);
        if (data_02142394->f8 == 0 && (data_027e0004 & 0x40000000)) {
            func_020fcec0();
            t = func_02104020();
            func_020fcea8();
            if (t != data_021396ac) {
                func_0203e328();
                for (;;) {
                }
            }
        }
    } else {
        data_02142394->f8 = data_02142398.base + data_02142398.used;
        data_02142398.used += (data_02142394->f30 + 3) & ~3;
        if (data_02142398.used >= data_02142398.size && (data_027e0004 & 0x40000000)) {
            func_020fcec0();
            t = func_02104020();
            func_020fcea8();
            if (t != data_021396ac) {
                func_0203e328();
                for (;;) {
                }
            }
        }
    }
    func_020ff688(data_021423c4, data_02142394->f8, data_02142394->f30);
    func_020d3134(data_021423c4, &h, useHeap);
    func_020d2dc4(data_021423c4, &h, useHeap);
    func_020d2be0(data_021423c4, &h, useHeap);
    if (data_027e0004 & 0x40000000) {
        func_020fcec0();
        t = func_02104020();
        func_020fcea8();
        if (t != data_021396ac) {
            func_0203e328();
            for (;;) {
            }
        }
    }
}
