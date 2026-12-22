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

extern G *data_02141ff4;
extern Pool data_02141ff8;
extern s32 data_027e0004;
extern s32 data_021392cc;

void func_020ff2b0(void *s, void *dst, s32 n);
void func_020ff244(void *s, void *pos, s32 whence);
void *func_0204660c(s32 size, s32 a, s32 b);
void func_020fcae8(void);
s32 func_02103c48(void);
void func_020fcad0(void);
void func_0203e3d4(void);

void func_020d2808(void *s, Hdr *h, s32 useHeap) {
    u16 idx[202];
    s32 len;
    s32 off;
    s32 i;
    s32 t;

    func_020ff2b0(s, idx, data_02141ff4->count * 2);
    if (useHeap) {
        data_02141ff4->tbl = func_0204660c(data_02141ff4->count * 4, 3, 4);
        if (data_02141ff4->tbl == 0 && (data_027e0004 & 0x40000000)) {
            func_020fcae8();
            t = func_02103c48();
            func_020fcad0();
            if (t != data_021392cc) {
                func_0203e3d4();
                for (;;) {
                }
            }
        }
        data_02141ff4->f10 = 0;
    } else {
        data_02141ff4->tbl = (void **) (data_02141ff8.base + data_02141ff8.used);
        data_02141ff8.used += data_02141ff4->count * 4;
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
    for (i = 0; i < data_02141ff4->count; i++) {
        func_020ff244(s, h->f0c + idx[i] * 4, 0);
        func_020ff2b0(s, &off, 4);
        func_020ff244(s, (void *) off, 0);
        func_020ff2b0(s, &len, 4);
        if (useHeap) {
            data_02141ff4->tbl[i] = func_0204660c(len + 1, 3, 4);
            if (data_02141ff4->tbl[i] == 0 && (data_027e0004 & 0x40000000)) {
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
            data_02141ff4->tbl[i] = data_02141ff8.base + data_02141ff8.used;
            data_02141ff8.used += (len + 4) & ~3;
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
        func_020ff2b0(s, data_02141ff4->tbl[i], len + 1);
    }
}
