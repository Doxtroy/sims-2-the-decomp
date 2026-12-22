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

extern u16 data_0212788c;
extern u16 data_02127888;
extern u8 *data_02139e64;
extern u8 data_021278b4;
extern u8 data_021278c4;
extern u8 data_021278bc;

extern void func_0203cf38(s32);
extern void func_0203c4c8(void);
extern void func_0203ce4c(s32);
extern void func_0203d190(s32, U16One);
extern void func_0203cb90(s32, s32);
extern U16Pair func_0203e1c4(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_02051b08(U16One);
extern void func_020519d8(s32, s32, s32);
extern void func_02058ac4(u8 *);
extern void func_020cf81c(u8 *);
extern void func_020ce754(u8 *);
extern void func_020cf2f8(u8 *);
extern void func_020cdc70(u8 *);
extern void func_020cde9c(u8 *);
extern void func_020cdac4(u8 *);
extern void func_020cebfc(u8 *);
extern void func_020ce104(u8 *);
extern void func_020cd918(u8 *);
extern u8 *func_02046814(s32, s32, s32);
extern u8 *func_020170c4(u8 *, s32);
extern void func_02049a88(u8 *, s32);
extern void func_02016708(u8 *, void *);
extern void func_020168a4(u8 *, s32);
extern s32 func_020c83c8(void);
extern void func_020165bc(u8 *, s32);

void func_020cffc0(u8 *a) {
    u8 fr[0x3c];
    u8 *pb;
    u16 *ph;
    u8 *o;
    u8 *g;

    func_0203cf38(0);
    func_0203c4c8();
    func_0203ce4c(0x1000);
    func_0203d190(2, *(U16One *) &data_0212788c);
    func_0203cb90(2, 0);
    pb    = fr + 0x38;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x34);
    ph[0] = 0;
    ph[1] = 0;
    func_0203e1c4(2, 0x21f3, 1, 0, 0, 0x100, *(U16Pair *) (fr + 0x34), *(U8Quad *) (fr + 0x38), 0);
    *(u16 *) (fr + 0) = data_02127888;
    func_0203d190(1, *(U16One *) (fr + 0));
    func_0203cb90(1, 0);
    func_02051b08(*(U16One *) (fr + 0));
    func_020519d8(3, 0, 0);
    g                    = data_02139e64;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = 4;
    *(s32 *) (g + 0xd98) = 0x1d;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    *(u8 *) (g + 0xda4)  = 1;
    *(u8 *) (g + 0xda5)  = 0;
    *(s32 *) (g + 0x8)   = 0;
    func_02058ac4(g);
    switch (*(s32 *) (a + 0x28)) {
        case 0:
            func_020cf81c(a);
            break;
        case 1:
            func_020ce754(a);
            break;
        case 2:
            func_020cf2f8(a);
            break;
        case 3:
            func_020cdc70(a);
            break;
        case 4:
            func_020cde9c(a);
            break;
        case 5:
            func_020cdac4(a);
            break;
        case 6:
            func_020cebfc(a);
            break;
        case 7:
            func_020ce104(a);
            break;
        case 8:
            func_020cd918(a);
            break;
    }
    *(s32 *) (fr + 0x8)  = 0xb0000;
    *(s32 *) (fr + 0x20) = 0xb0000;
    *(s32 *) (fr + 0x4)  = 0;
    *(s32 *) (fr + 0x1c) = 0;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x2c) = o;
    func_02049a88(*(u8 **) (a + 0x2c), 2);
    func_02016708(*(u8 **) (a + 0x2c), &data_021278b4);
    *(s32 *) (*(u8 **) (a + 0x2c) + 0x50) = *(s32 *) (fr + 0x1c);
    *(s32 *) (*(u8 **) (a + 0x2c) + 0x54) = *(s32 *) (fr + 0x20);
    func_020168a4(*(u8 **) (a + 0x2c), 2);
    o                    = *(u8 **) (a + 0x2c);
    *(u32 *) (o + 4)     = *(u32 *) (o + 4) | 0x10;
    *(s32 *) (fr + 0x10) = 0xac000;
    *(s32 *) (fr + 0x28) = 0xac000;
    *(s32 *) (fr + 0xc)  = 0xee000;
    *(s32 *) (fr + 0x24) = 0xee000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x30) = o;
    func_02049a88(*(u8 **) (a + 0x30), 1);
    func_02016708(*(u8 **) (a + 0x30), &data_021278c4);
    *(s32 *) (*(u8 **) (a + 0x30) + 0x50) = *(s32 *) (fr + 0x24);
    *(s32 *) (*(u8 **) (a + 0x30) + 0x54) = *(s32 *) (fr + 0x28);
    func_020168a4(*(u8 **) (a + 0x30), 2);
    o                    = *(u8 **) (a + 0x30);
    *(u32 *) (o + 4)     = *(u32 *) (o + 4) & ~1;
    *(s32 *) (fr + 0x18) = 0xac000;
    *(s32 *) (fr + 0x30) = 0xac000;
    *(s32 *) (fr + 0x14) = 0xee000;
    *(s32 *) (fr + 0x2c) = 0xee000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x34) = o;
    func_02049a88(*(u8 **) (a + 0x34), 4);
    func_02016708(*(u8 **) (a + 0x34), &data_021278bc);
    *(s32 *) (*(u8 **) (a + 0x34) + 0x50) = *(s32 *) (fr + 0x2c);
    *(s32 *) (*(u8 **) (a + 0x34) + 0x54) = *(s32 *) (fr + 0x30);
    func_020168a4(*(u8 **) (a + 0x34), 2);
    *(s32 *) (a + 0x38) = 0;
    *(s32 *) (a + 0x38) = *(s32 *) (a + 0x38) + 1;
    *(s32 *) (a + 0x38) = 0;
    *(s32 *) (a + 0x3c) = func_020c83c8();
    func_020165bc(*(u8 **) (a + 0x2c), (*(s32 *) (a + 0x3c) + 1) & 0xff);
}
