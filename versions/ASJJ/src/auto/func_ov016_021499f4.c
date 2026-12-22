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
extern u16 data_ov016_0214a570;

extern void func_02051b54(s32, s32, s32);
extern s32 func_020524a8(s32);
extern s32 func_0205134c(s32, s32, s32, s32, s32);
extern void func_0203d23c(s32, U16One);
extern void func_0203e270(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_0203d0d8(s32);
extern void func_0204ee8c(u16, u8);
extern void func_0203d0ac(s32);
extern void func_0203d100(s32, s32);

void func_ov016_021499f4(u8 *arg0) {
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
        func_02051b54(3, 0, 0);
        h = func_0205134c(1, 0x76, 0x27, func_020524a8(6), 1);
        h = func_0205134c(h, 0x76, 0x4e, func_020524a8(7), 1);
        h = func_0205134c(h, 0x76, 0x76, func_020524a8(0x27), 1);
        func_0205134c(h, 0x76, 0x9f, func_020524a8(9), 1);
        func_0203d23c(2, *(U16One *) &data_ov016_0214a570);
        pp    = (u8 *) &q;
        pp[0] = 0;
        pp[1] = 0;
        pp[2] = 0;
        pp[3] = 0;
        ph    = (u16 *) &p;
        ph[0] = 0;
        ph[1] = 0;
        func_0203e270(2, 0x1ec0, 1, 0, 0, 0x100, p, q, 0);
        func_0203d0d8(2);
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
        func_0204ee8c(0x10 - arg0[0x24], arg0[0x24]);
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
    func_0203d0ac(1);
    func_0203d100(0, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    arg0[0x25]++;
}
