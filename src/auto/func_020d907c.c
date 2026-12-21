/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *buf;
    s32 x4;
    u8 *x8;
    volatile u32 flags;
    u8 b10;
    u8 b11;
    volatile u16 cur;
    u8 pad14[0x590 - 0x14];
    u8 b590;
    u8 pad591[0x634 - 0x591];
    u8 b634[0x20];
    u8 pad654[0x65a - 0x654];
    u8 b65a;
    u8 b65b;
    u8 pad65c[0x664 - 0x65c];
    u8 b664;
    u8 b665;
} G;

typedef struct {
    u8 pad0[0x54];
    volatile u16 w54;
    u8 pad56[2];
    volatile u16 w58;
    u8 pad5a[8];
    volatile u16 w62;
} H;

extern G data_02142848;
extern H data_02142e48;
extern u8 data_02142504[];
extern u8 data_02136c00[];
extern u8 data_02142548[];

void func_020ffc4c(void *);
void func_020ff8fc(void *, void *);
void func_020d4d18(void);
void func_02046384(void *, s32, s32);
void *func_020465f8(s32, s32, s32);
void func_020fd734(s32);
void func_020fd1a8(s32);
void func_020fd174(s32, s32, s32, s32);
void func_020fd2e4(s32, s32);
void *func_020462cc(void *, void *, u32);
void func_020fd3a0(s32, s32, s32, s32);
void func_020d3f48(s32);
void func_020d8ea0(void);

static inline void SetRate(u32 arg0) {
    s32 flag;
    volatile u16 *p;
    volatile u32 *q;
    s32 x0, x1, x2;

    if (arg0 == data_02142848.cur) {
        return;
    }
    if (data_02142848.flags & 4) {
        flag = 1;
    } else {
        flag = 0;
        if (data_02142848.flags & 4) {
        } else {
            func_020fd734(1);
            x1 = data_02142848.b65a;
            x0 = data_02142e48.w58;
            x2 = data_02142848.b65b;
            func_020fd3a0(x0, x1, x2, flag);
            *(volatile u16 *) 0x400010a = flag;
            *(volatile u16 *) 0x400010e = flag;
            data_02142848.flags |= 4;
        }
    }
    data_02142848.cur           = arg0;
    p                           = (volatile u16 *) 0x4000280;
    *p                          = 0;
    *(volatile u32 *) 0x4000290 = 0xFFB0FF;
    q                           = (volatile u32 *) 0x4000298;
    q[0]                        = arg0;
    q[1]                        = 0;
    while (*p & 0x8000) {
    }
    data_02142e48.w62 = (*(volatile u32 *) 0x40002a0 + 0x10) & ~0x1F;
    func_020d3f48(4);
    if (flag) {
        return;
    }
    func_020d8ea0();
}

void func_020d907c(void) {
    s32 j;
    u8 *p;
    s32 i;
    u32 seed;
    u16 t;

    func_020ffc4c(data_02142504);
    func_020ff8fc(data_02142504, data_02136c00);
    func_020d4d18();
    func_02046384(&data_02142848, 0, 0x668);
    func_02046384(data_02142548, 0, 0x300);
    data_02142848.buf = func_020465f8(0x2000, 3, 4);
    p                 = func_020465f8(0x368, 3, 4);
    data_02142848.x8  = p;
    data_02142848.x8  = (u8 *) (((u32) p + 0x1FF) & ~0x1FF);
    seed              = 0x69946CF3;
    for (i = 0; i < 0x168; i++) {
        seed                = seed * 0x10DCD + 0x12D687;
        data_02142848.x8[i] = seed & 0x3F;
    }
    data_02142e48.w58  = 5;
    t                  = data_02142e48.w58;
    data_02142848.b10  = 0x10;
    data_02142848.b11  = 0x10;
    data_02142848.b664 = 0x7F;
    data_02142848.b665 = 0x7F;
    data_02142848.b65a = 0;
    data_02142848.b65b = 1;
    data_02142e48.w54  = ~t;
    data_02142848.b590 = 7;
    for (j = 0; j < 0x20; j++) {
        data_02142848.b634[j] = 3;
    }
    func_020fd734(3);
    func_020fd1a8(0x7F);
    func_020fd174(0, 0, 0, 0);
    func_020fd2e4(0xFFFF, 0);
    func_020462cc((void *) 0x2001104, (void *) 0x2001164, 0x30);
    data_02142848.flags = 7;
    SetRate(0x8000);
}
