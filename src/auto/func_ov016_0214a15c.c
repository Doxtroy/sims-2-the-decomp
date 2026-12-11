/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

typedef struct {
    s32 A[6];
    s32 B[6];
    U16Pair hh;
    U8Quad bb;
} Fr;

extern s32 data_027e0000;
extern s32 data_027e0004;
extern u16 data_ov016_0214ab40;
extern u8 data_ov016_0214ab5c;
extern s16 data_ov016_0214ab64[];
extern s16 data_ov016_0214ab6c[];
extern u8 data_ov016_0214ab74;
extern u8 data_ov016_0214ab7c;

void func_0203cdd4(s32);
void func_0203d208(s32, U16One);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_0203d0cc(s32, s32);
void func_0204ef3c(s32, s32);
void func_0204eef0(s32, s32);
u8 *func_0204688c(s32, s32, s32);
u8 *func_020170c4(u8 *, s32);
void func_02049b00(u8 *, s32);
void func_02016708(u8 *, u8 *);
void func_020168a4(u8 *, s32);

void func_ov016_0214a15c(u8 *arg0) {
    Fr fr;
    u8 *pb;
    u16 *pa;
    u8 *o;
    u8 *p;
    s32 x;
    s32 y;
    u8 i;

    if (arg0[0x24] != 0) {
        arg0[0x24]--;
        return;
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203cdd4(0);
    data_027e0004 |= 0x400000;
    func_0203d208(3, *(U16One *) &data_ov016_0214ab40);
    pb    = (u8 *) &fr.bb;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &fr.hh;
    pa[0] = 0;
    pa[1] = 0;
    func_0203e23c(3, 0x1ec1, 1, 0, 0, 0x100, fr.hh, fr.bb, 0);
    func_0203d0cc(1, 0);
    func_0203d0cc(0, 1);
    func_0204ef3c(2, 0x1d);
    func_0204eef0(0x10, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    arg0[0x25]++;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    for (i = 0; i < 4; i++) {
        o = func_0204688c(0x74, 0, 4);
        if (o != 0) {
            o = func_020170c4(o, 0);
        }
        *(u8 **) (arg0 + i * 4 + 0x28) = o;
        func_02049b00(*(u8 **) (arg0 + i * 4 + 0x28), 1);
        func_02016708(*(u8 **) (arg0 + i * 4 + 0x28), &data_ov016_0214ab7c);
        func_020168a4(*(u8 **) (arg0 + i * 4 + 0x28), 2);
        x                                                = data_ov016_0214ab64[i] << 12;
        fr.A[0]                                          = x;
        fr.B[0]                                          = x;
        *(s32 *) (*(u8 **) (arg0 + i * 4 + 0x28) + 0x50) = x;
        y                                                = data_ov016_0214ab6c[i] << 12;
        fr.A[1]                                          = y;
        fr.B[1]                                          = y;
        *(s32 *) (*(u8 **) (arg0 + i * 4 + 0x28) + 0x54) = y;
        o                                                = func_0204688c(0x74, 0, 4);
        if (o != 0) {
            o = func_020170c4(o, 0);
        }
        *(u8 **) (arg0 + i * 4 + 0x38) = o;
        func_02049b00(*(u8 **) (arg0 + i * 4 + 0x38), 2);
        func_02016708(*(u8 **) (arg0 + i * 4 + 0x38), &data_ov016_0214ab74);
        func_020168a4(*(u8 **) (arg0 + i * 4 + 0x38), 2);
        p = *(u8 **) (arg0 + i * 4 + 0x38);
        *(s32 *) (p + 4) &= ~1;
        x                                                = data_ov016_0214ab64[i] << 12;
        fr.A[2]                                          = x;
        fr.B[2]                                          = x;
        *(s32 *) (*(u8 **) (arg0 + i * 4 + 0x38) + 0x50) = x;
        y                                                = data_ov016_0214ab6c[i] << 12;
        fr.A[3]                                          = y;
        fr.B[3]                                          = y;
        *(s32 *) (*(u8 **) (arg0 + i * 4 + 0x38) + 0x54) = y;
    }
    o = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (arg0 + 0x48) = o;
    func_02049b00(*(u8 **) (arg0 + 0x48), 3);
    func_02016708(*(u8 **) (arg0 + 0x48), &data_ov016_0214ab5c);
    func_020168a4(*(u8 **) (arg0 + 0x48), 2);
    x                                        = 0x42000;
    fr.A[4]                                  = x;
    fr.B[4]                                  = x;
    *(s32 *) (*(u8 **) (arg0 + 0x48) + 0x50) = x;
    y                                        = 0x9c000;
    fr.A[5]                                  = y;
    fr.B[5]                                  = y;
    *(s32 *) (*(u8 **) (arg0 + 0x48) + 0x54) = y;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
