/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[0xC];
    void **tbl;
    s32 f10;
    u8 p14[0x33 - 0x14];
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
    u8 p0[0xC];
    u8 *f0c;
} Hdr;

extern G *data_02142394;
extern Pool data_02142398;
extern s32 data_027e0004;
extern s32 data_021396ac;

void func_020ff688(void *s, void *dst, s32 n);
void func_020ff61c(void *s, void *pos, s32 whence);
void *func_02046580(s32 size, s32 a, s32 b);
void func_020fcec0(void);
s32 func_02104020(void);
void func_020fcea8(void);
void func_0203e328(void);

void func_020d2be0(void *s, Hdr *h, s32 useHeap) {
    u16 idx[202];
    s32 len;
    s32 off;
    s32 i;
    s32 t;

    func_020ff688(s, idx, data_02142394->count * 2);
    if (useHeap) {
        data_02142394->tbl = func_02046580(data_02142394->count * 4, 3, 4);
        if (data_02142394->tbl == 0 && (data_027e0004 & 0x40000000)) {
            func_020fcec0();
            t = func_02104020();
            func_020fcea8();
            if (t != data_021396ac) {
                func_0203e328();
                for (;;) {
                }
            }
        }
        data_02142394->f10 = 0;
    } else {
        data_02142394->tbl = (void **) (data_02142398.base + data_02142398.used);
        data_02142398.used += data_02142394->count * 4;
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
    for (i = 0; i < data_02142394->count; i++) {
        func_020ff61c(s, h->f0c + idx[i] * 4, 0);
        func_020ff688(s, &off, 4);
        func_020ff61c(s, (void *) off, 0);
        func_020ff688(s, &len, 4);
        if (useHeap) {
            data_02142394->tbl[i] = func_02046580(len + 1, 3, 4);
            if (data_02142394->tbl[i] == 0 && (data_027e0004 & 0x40000000)) {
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
            data_02142394->tbl[i] = data_02142398.base + data_02142398.used;
            data_02142398.used += (len + 4) & ~3;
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
        func_020ff688(s, data_02142394->tbl[i], len + 1);
    }
}
