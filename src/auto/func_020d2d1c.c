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

extern G *data_021424d4;
extern Pool data_021424d8;
extern s32 data_027e0004;
extern s32 data_021397ec;

void func_020ff7c4(void *s, void *dst, s32 n);
void func_020ff758(void *s, void *pos, s32 whence);
void *func_020465f8(s32 size, s32 a, s32 b);
void func_020fcffc(void);
s32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);

void func_020d2d1c(void *s, Hdr *h, s32 useHeap) {
    u16 idx[202];
    s32 len;
    s32 off;
    s32 i;
    s32 t;

    func_020ff7c4(s, idx, data_021424d4->count * 2);
    if (useHeap) {
        data_021424d4->tbl = func_020465f8(data_021424d4->count * 4, 3, 4);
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
        data_021424d4->f10 = 0;
    } else {
        data_021424d4->tbl = (void **) (data_021424d8.base + data_021424d8.used);
        data_021424d8.used += data_021424d4->count * 4;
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
    for (i = 0; i < data_021424d4->count; i++) {
        func_020ff758(s, h->f0c + idx[i] * 4, 0);
        func_020ff7c4(s, &off, 4);
        func_020ff758(s, (void *) off, 0);
        func_020ff7c4(s, &len, 4);
        if (useHeap) {
            data_021424d4->tbl[i] = func_020465f8(len + 1, 3, 4);
            if (data_021424d4->tbl[i] == 0 && (data_027e0004 & 0x40000000)) {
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
            data_021424d4->tbl[i] = data_021424d8.base + data_021424d8.used;
            data_021424d8.used += (len + 4) & ~3;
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
        func_020ff7c4(s, data_021424d4->tbl[i], len + 1);
    }
}
