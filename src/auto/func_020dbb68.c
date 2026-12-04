/* compiler: 1.2/sp3 */
#include "m2c.h"

extern s32 data_02142ed0;

u32 func_020daea8(void);
u32 func_020ff7c4(void *, u32, u32);
void func_020dc090(u8 *, u32, u32);

typedef struct {
    u8 pad[0x40];
    u32 f40;
    u8 pad44[8];
    u32 f4c;
    u32 f50;
    u32 f54;
    u32 f58;
} Sub;

u32 func_020dbb68(u8 *o) {
    u32 n;
    u32 t0;
    s32 busy;
    u32 avail;
    s32 dt;
    Sub *s;
    Sub *s2;
    void *volatile src;

    busy = *(volatile s32 *) (o + 0x2c);
    n    = 0;

    if (*(volatile s32 *) (o + 0x20) != 0) {
        return n;
    }
    if (*(s32 *) (o + 0x50) != 0) {
        return n;
    }
    data_02142ed0++;
    avail = *(volatile u32 *) (o + 0xb8) - *(volatile u32 *) (o + 0x94);
    if (*(volatile u32 *) (o + 0xa0) >= 0x1000 && avail >= 0x1000) {
        t0                  = func_020daea8();
        *(s32 *) (o + 0x24) = 1;
        if (*(void *volatile *) (o + 0xb0) != NULL) {
            src = *(void *volatile *) (o + 0xb0);
        } else {
            src = o + 0x54;
        }
        n                   = func_020ff7c4(src, *(u32 *) (o + 0xac), 0x1000);
        *(s32 *) (o + 0x24) = 0;
        if (n < 0x1000) {
            *(s32 *) (o + 0x20) = 1;
        }
        *(u32 *) (o + 0x28) += n;
        s = (Sub *) (o + 0x54);
        s->f40 += n;
        s->f58 += n;
        if (*(u32 *) (o + 0xac) >= *(u32 *) (o + 0xa8)) {
            *(u32 *) (o + 0xac) = *(u32 *) (o + 0xa4);
        }
        s2 = (Sub *) (o + 0x54);
        s2->f4c -= n;
        *(volatile u32 *) (o + 0x4c) += n;
        if (*(volatile u32 *) (o + 0x4c) > *(u32 *) (o + 0x44)) {
            *(u32 *) (o + 0x44) = *(volatile u32 *) (o + 0x4c);
        }
        if (*(s32 *) (o + 0xbc) != 0) {
            func_020dc090(o, n, t0);
        }
        dt = func_020daea8() - t0;
        *(s32 *) (o + 0x30) += dt;
        if (busy != 0 || *(s32 *) (o + 0x2c) != 0) {
            *(s32 *) (o + 0x3c) += dt;
        } else {
            *(s32 *) (o + 0x38) += dt;
        }
    } else {
        *(u32 *) (o + 0x48) = *(u32 *) (o + 0x4c);
    }
    data_02142ed0--;
    return n;
}
