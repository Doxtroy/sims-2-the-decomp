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
extern u16 data_ov016_0214aa10;

extern void func_020519d8(s32, s32, s32);
extern s32 func_020521e0(s32);
extern s32 func_020512c0(s32, s32, s32, s32, s32);
extern void func_0203d190(s32, U16One);
extern void func_0203e1c4(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_0203d02c(s32);
extern void func_0204ee78(u16, u8);
extern void func_0203d000(s32);
extern void func_0203d054(s32, s32);

void func_ov016_02149d94(u8 *arg0) {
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
        func_020519d8(3, 0, 0);
        h = func_020512c0(1, 0x76, 0x27, func_020521e0(6), 1);
        h = func_020512c0(h, 0x76, 0x4e, func_020521e0(7), 1);
        h = func_020512c0(h, 0x76, 0x76, func_020521e0(0x27), 1);
        func_020512c0(h, 0x76, 0x9f, func_020521e0(9), 1);
        func_0203d190(2, *(U16One *) &data_ov016_0214aa10);
        pp    = (u8 *) &q;
        pp[0] = 0;
        pp[1] = 0;
        pp[2] = 0;
        pp[3] = 0;
        ph    = (u16 *) &p;
        ph[0] = 0;
        ph[1] = 0;
        func_0203e1c4(2, 0x1ec0, 1, 0, 0, 0x100, p, q, 0);
        func_0203d02c(2);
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
        func_0204ee78(0x10 - arg0[0x24], arg0[0x24]);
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
    func_0203d000(1);
    func_0203d054(0, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    arg0[0x25]++;
}
