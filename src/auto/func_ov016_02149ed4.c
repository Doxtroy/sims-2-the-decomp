/* compiler: 1.2/sp2p3 */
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

extern s32 data_027e0000;
extern s32 data_027e0004;
extern u16 data_ov016_0214ab50;

extern void func_02051a50(s32, s32, s32);
extern s32 func_02052258(s32);
extern s32 func_02051338(s32, s32, s32, s32, s32);
extern void func_0203d208(s32, U16One);
extern void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_0203d0a4(s32);
extern void func_0204eef0(u16, u8);
extern void func_0203d078(s32);
extern void func_0203d0cc(s32, s32);

void func_ov016_02149ed4(u8 *arg0) {
    U16Pair p;
    U8Quad q;
    u8 *pp;
    u16 *ph;
    s32 h;

    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (data_027e0004 & 0x400000) {
        data_027e0004 &= ~0x400000;
        func_02051a50(3, 0, 0);
        h = func_02051338(1, 0x76, 0x27, func_02052258(6), 1);
        h = func_02051338(h, 0x76, 0x4e, func_02052258(7), 1);
        h = func_02051338(h, 0x76, 0x76, func_02052258(0x27), 1);
        func_02051338(h, 0x76, 0x9f, func_02052258(9), 1);
        func_0203d208(2, *(U16One *) &data_ov016_0214ab50);
        pp    = (u8 *) &q;
        pp[0] = 0;
        pp[1] = 0;
        pp[2] = 0;
        pp[3] = 0;
        ph    = (u16 *) &p;
        ph[0] = 0;
        ph[1] = 0;
        func_0203e23c(2, 0x1ec0, 1, 0, 0, 0x100, p, q, 0);
        func_0203d0a4(2);
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (arg0[0x24] < 0x10) {
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
        func_0204eef0(0x10 - arg0[0x24], arg0[0x24]);
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
        arg0[0x24]++;
        return;
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203d078(1);
    func_0203d0cc(0, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    arg0[0x25]++;
}
