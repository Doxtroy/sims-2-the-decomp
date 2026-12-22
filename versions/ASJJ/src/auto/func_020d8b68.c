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

extern G data_02142368;
extern H data_02142968;
extern u8 data_02142024[];
extern u8 data_021366ec[];
extern u8 data_02142068[];

void func_020ff738(void *);
void func_020ff3e8(void *, void *);
void func_020d4804(void);
void func_02046398(void *, s32, s32);
void *func_0204660c(s32, s32, s32);
void func_020fd220(s32);
void func_020fcc94(s32);
void func_020fcc60(s32, s32, s32, s32);
void func_020fcdd0(s32, s32);
void *func_020462e0(void *, void *, u32);
void func_020fce8c(s32, s32, s32, s32);
void func_020d3a34(s32);
void func_020d898c(void);

static inline void SetRate(u32 arg0) {
    s32 flag;
    volatile u16 *p;
    volatile u32 *q;
    s32 x0, x1, x2;

    if (arg0 == data_02142368.cur) {
        return;
    }
    if (data_02142368.flags & 4) {
        flag = 1;
    } else {
        flag = 0;
        if (data_02142368.flags & 4) {
        } else {
            func_020fd220(1);
            x1 = data_02142368.b65a;
            x0 = data_02142968.w58;
            x2 = data_02142368.b65b;
            func_020fce8c(x0, x1, x2, flag);
            *(volatile u16 *) 0x400010a = flag;
            *(volatile u16 *) 0x400010e = flag;
            data_02142368.flags |= 4;
        }
    }
    data_02142368.cur           = arg0;
    p                           = (volatile u16 *) 0x4000280;
    *p                          = 0;
    *(volatile u32 *) 0x4000290 = 0xFFB0FF;
    q                           = (volatile u32 *) 0x4000298;
    q[0]                        = arg0;
    q[1]                        = 0;
    while (*p & 0x8000) {
    }
    data_02142968.w62 = (*(volatile u32 *) 0x40002a0 + 0x10) & ~0x1F;
    func_020d3a34(4);
    if (flag) {
        return;
    }
    func_020d898c();
}

void func_020d8b68(void) {
    s32 j;
    u8 *p;
    s32 i;
    u32 seed;
    u16 t;

    func_020ff738(data_02142024);
    func_020ff3e8(data_02142024, data_021366ec);
    func_020d4804();
    func_02046398(&data_02142368, 0, 0x668);
    func_02046398(data_02142068, 0, 0x300);
    data_02142368.buf = func_0204660c(0x2000, 3, 4);
    p                 = func_0204660c(0x368, 3, 4);
    data_02142368.x8  = p;
    data_02142368.x8  = (u8 *) (((u32) p + 0x1FF) & ~0x1FF);
    seed              = 0x69946CF3;
    for (i = 0; i < 0x168; i++) {
        seed                = seed * 0x10DCD + 0x12D687;
        data_02142368.x8[i] = seed & 0x3F;
    }
    data_02142968.w58  = 5;
    t                  = data_02142968.w58;
    data_02142368.b10  = 0x10;
    data_02142368.b11  = 0x10;
    data_02142368.b664 = 0x7F;
    data_02142368.b665 = 0x7F;
    data_02142368.b65a = 0;
    data_02142368.b65b = 1;
    data_02142968.w54  = ~t;
    data_02142368.b590 = 7;
    for (j = 0; j < 0x20; j++) {
        data_02142368.b634[j] = 3;
    }
    func_020fd220(3);
    func_020fcc94(0x7F);
    func_020fcc60(0, 0, 0, 0);
    func_020fcdd0(0xFFFF, 0);
    func_020462e0((void *) 0x2001104, (void *) 0x2001164, 0x30);
    data_02142368.flags = 7;
    SetRate(0x8000);
}
