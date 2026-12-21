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

extern u16 data_021279c8;
extern u16 data_021279c4;
extern u8 *data_02139fa4;
extern u8 data_021279f0;
extern u8 data_02127a00;
extern u8 data_021279f8;

extern void func_0203cfb0(s32);
extern void func_0203c540(void);
extern void func_0203cec4(s32);
extern void func_0203d208(s32, U16One);
extern void func_0203cc08(s32, s32);
extern U16Pair func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void func_02051b80(U16One);
extern void func_02051a50(s32, s32, s32);
extern void func_02058b3c(u8 *);
extern void func_020cf958(u8 *);
extern void func_020ce890(u8 *);
extern void func_020cf434(u8 *);
extern void func_020cddac(u8 *);
extern void func_020cdfd8(u8 *);
extern void func_020cdc00(u8 *);
extern void func_020ced38(u8 *);
extern void func_020ce240(u8 *);
extern void func_020cda54(u8 *);
extern u8 *func_0204688c(s32, s32, s32);
extern u8 *func_020170c4(u8 *, s32);
extern void func_02049b00(u8 *, s32);
extern void func_02016708(u8 *, void *);
extern void func_020168a4(u8 *, s32);
extern s32 func_020c8490(void);
extern void func_020165bc(u8 *, s32);

void func_020d00fc(u8 *a) {
    u8 fr[0x3c];
    u8 *pb;
    u16 *ph;
    u8 *o;
    u8 *g;

    func_0203cfb0(0);
    func_0203c540();
    func_0203cec4(0x1000);
    func_0203d208(2, *(U16One *) &data_021279c8);
    func_0203cc08(2, 0);
    pb    = fr + 0x38;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x34);
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(2, 0x21f3, 1, 0, 0, 0x100, *(U16Pair *) (fr + 0x34), *(U8Quad *) (fr + 0x38), 0);
    *(u16 *) (fr + 0) = data_021279c4;
    func_0203d208(1, *(U16One *) (fr + 0));
    func_0203cc08(1, 0);
    func_02051b80(*(U16One *) (fr + 0));
    func_02051a50(3, 0, 0);
    g                    = data_02139fa4;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = 4;
    *(s32 *) (g + 0xd98) = 0x1d;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    *(u8 *) (g + 0xda4)  = 1;
    *(u8 *) (g + 0xda5)  = 0;
    *(s32 *) (g + 0x8)   = 0;
    func_02058b3c(g);
    switch (*(s32 *) (a + 0x28)) {
        case 0:
            func_020cf958(a);
            break;
        case 1:
            func_020ce890(a);
            break;
        case 2:
            func_020cf434(a);
            break;
        case 3:
            func_020cddac(a);
            break;
        case 4:
            func_020cdfd8(a);
            break;
        case 5:
            func_020cdc00(a);
            break;
        case 6:
            func_020ced38(a);
            break;
        case 7:
            func_020ce240(a);
            break;
        case 8:
            func_020cda54(a);
            break;
    }
    *(s32 *) (fr + 0x8)  = 0xb0000;
    *(s32 *) (fr + 0x20) = 0xb0000;
    *(s32 *) (fr + 0x4)  = 0;
    *(s32 *) (fr + 0x1c) = 0;
    o                    = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x2c) = o;
    func_02049b00(*(u8 **) (a + 0x2c), 2);
    func_02016708(*(u8 **) (a + 0x2c), &data_021279f0);
    *(s32 *) (*(u8 **) (a + 0x2c) + 0x50) = *(s32 *) (fr + 0x1c);
    *(s32 *) (*(u8 **) (a + 0x2c) + 0x54) = *(s32 *) (fr + 0x20);
    func_020168a4(*(u8 **) (a + 0x2c), 2);
    o                    = *(u8 **) (a + 0x2c);
    *(u32 *) (o + 4)     = *(u32 *) (o + 4) | 0x10;
    *(s32 *) (fr + 0x10) = 0xac000;
    *(s32 *) (fr + 0x28) = 0xac000;
    *(s32 *) (fr + 0xc)  = 0xee000;
    *(s32 *) (fr + 0x24) = 0xee000;
    o                    = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x30) = o;
    func_02049b00(*(u8 **) (a + 0x30), 1);
    func_02016708(*(u8 **) (a + 0x30), &data_02127a00);
    *(s32 *) (*(u8 **) (a + 0x30) + 0x50) = *(s32 *) (fr + 0x24);
    *(s32 *) (*(u8 **) (a + 0x30) + 0x54) = *(s32 *) (fr + 0x28);
    func_020168a4(*(u8 **) (a + 0x30), 2);
    o                    = *(u8 **) (a + 0x30);
    *(u32 *) (o + 4)     = *(u32 *) (o + 4) & ~1;
    *(s32 *) (fr + 0x18) = 0xac000;
    *(s32 *) (fr + 0x30) = 0xac000;
    *(s32 *) (fr + 0x14) = 0xee000;
    *(s32 *) (fr + 0x2c) = 0xee000;
    o                    = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x34) = o;
    func_02049b00(*(u8 **) (a + 0x34), 4);
    func_02016708(*(u8 **) (a + 0x34), &data_021279f8);
    *(s32 *) (*(u8 **) (a + 0x34) + 0x50) = *(s32 *) (fr + 0x2c);
    *(s32 *) (*(u8 **) (a + 0x34) + 0x54) = *(s32 *) (fr + 0x30);
    func_020168a4(*(u8 **) (a + 0x34), 2);
    *(s32 *) (a + 0x38) = 0;
    *(s32 *) (a + 0x38) = *(s32 *) (a + 0x38) + 1;
    *(s32 *) (a + 0x38) = 0;
    *(s32 *) (a + 0x3c) = func_020c8490();
    func_020165bc(*(u8 **) (a + 0x2c), (*(s32 *) (a + 0x3c) + 1) & 0xff);
}
