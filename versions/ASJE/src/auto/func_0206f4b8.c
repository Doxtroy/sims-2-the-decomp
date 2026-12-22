/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W32;

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x4e8 - 0x10];
    void *x4e8;
    u8 pad4ec[0x4f4 - 0x4ec];
    u8 *x4f4;
    u8 *x4f8;
    u8 *x4fc;
    u8 *x500;
    BgCnt x504;
    u16 pad506;
    s32 x508;
    u8 pad50c[0x514 - 0x50c];
    s32 x514;
    s32 x518;
    s32 x51c;
    s32 x520;
    s32 x524;
    s32 x528;
    s32 x52c;
    s32 x530;
    u8 pad534[0x634 - 0x534];
    u8 x634;
} Obj;

extern BgCnt data_0211f804;
extern u8 data_02132364[];
extern u8 data_02132390[];
extern s32 data_0213e3c0[];
extern u8 data_0211f808[];
extern u8 data_0211f810[];

s32 func_020521e0(s32);
void func_020519d8(s32, s32, s32);
void *func_02018578(void *);
void func_02018520(void *, s32, s32);
void func_0206f078(Obj *);
void func_0203d190(s32, BgCnt);
void func_0203c97c(s32, s32, s32);
void func_02051b08(BgCnt);
void func_0203cb90(s32, s32);
void func_0203c2bc(s32, s32);
s32 func_020444c0(s32);
void func_0203c854(s32, u16, u16, s32);
s32 func_02044560(s32);
u16 func_0203d0b8(s32);
void func_0203d054(s32, s32);
u8 *func_02046814(s32, s32, s32);
u8 *func_020170c4(u8 *, s32);
void func_02017768(u8 *, s32);
void func_02016708(u8 *, void *);
void func_02017380(u8 *, W32, W32, W32, W32);
void func_02015354(void *, s32);
void func_0206fa04(void *, void *, void *);
void func_0206e260(void *, void *);
void func_0206e28c(u8 *, s32);

void func_0206f4b8(Obj *arg0) {
    u8 F[0x74];
    u8 *p;
    s32 t;
    s32 *d;

    *(s32 *) (F + 0x8 - 4) = func_020521e0(0x72D);
    func_020519d8(3, 0, 0);
    arg0->x4e8 = func_02018578(F + 0x8 - 4);
    func_02018520(arg0->x4e8, 0x80, 0xB);
    func_0206f078(arg0);
    arg0->x504            = data_0211f804;
    arg0->x504.screenBase = (u16) * (s32 *) (arg0->xc + 0x78);
    arg0->x504.charBase   = (u16) * (s32 *) (arg0->xc + 0x7C);
    func_0203d190(3, arg0->x504);
    func_0203c97c(3, 0, 0);
    func_02051b08(arg0->x504);
    func_0203cb90(3, 0);
    arg0->x51c = 1;
    func_0203c2bc(3, -0x560000);
    func_0203c2bc(1, -0x560000);
    arg0->x524 = arg0->x51c;
    func_0203c854(3, arg0->x51c, 1, func_020444c0(0xE4C));
    arg0->x51c++;
    arg0->x508 = func_02044560(0xE4D);
    func_0203c97c(1, 1, 10);
    *(u16 *) (F + 0x4 - 4)   = func_0203d0b8(1);
    *(BgCnt *) (F + 0x6 - 4) = *(BgCnt *) (F + 0x4 - 4);
    arg0->x528               = ((BgCnt *) (F + 0x6 - 4))->priority;
    func_0203d054(1, 2);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    arg0->x4f4              = p;
    *(s32 *) (F + 0xC - 4)  = 0x3D000;
    *(s32 *) (F + 0x10 - 4) = 0x66000;
    d                       = (s32 *) (arg0->x4f4 + 0x50);
    d[0]                    = *(s32 *) (F + 0xC - 4);
    t                       = *(s32 *) (F + 0x10 - 4);
    *(s32 *) (F + 0x44 - 4) = t;
    d[1]                    = t;
    *(s32 *) (arg0->x4f4 + 4) &= ~1;
    *(s32 *) (arg0->x4f4 + 0x14) = (*(s32 *) (arg0->x4f4 + 0x14) & ~0xF000) | 0x5000;
    *(s32 *) (arg0->x4f4 + 0x14) = (*(s32 *) (arg0->x4f4 + 0x14) & ~0xC00) | 0x800;

    p = func_02046814(0x98, 0, 4);
    if (p != NULL) {
        func_02017768(p, 0);
        *(u8 **) p              = data_02132364;
        *(Obj **) (p + 0x90)    = arg0;
        *(s32 *) (p + 0x14)     = (*(s32 *) (p + 0x14) & ~0xF000) | 0x6000;
        *(s32 *) (p + 0x14)     = (*(s32 *) (p + 0x14) & ~0xC00) | 0x400;
        t                       = data_0213e3c0[0];
        *(s32 *) (F + 0x48 - 4) = t;
        *(s32 *) (p + 0x50)     = t;
        t                       = data_0213e3c0[1];
        *(s32 *) (F + 0x4C - 4) = t;
        *(s32 *) (p + 0x54)     = t;
        func_02016708(p, data_0211f808);
        *(s32 *) (F + 0x20 - 4) = -0x8000;
        *(s32 *) (F + 0x24 - 4) = 0x10000;
        *(s32 *) (F + 0x28 - 4) = 0x8000;
        *(s32 *) (F + 0x1C - 4) = -0x10000;
        func_02017380(p, *(W32 *) (F + 0x1C - 4), *(W32 *) (F + 0x20 - 4), *(W32 *) (F + 0x24 - 4), *(W32 *) (F + 0x28 - 4));
    }
    arg0->x4f8 = p;

    p = func_02046814(0x98, 0, 4);
    if (p != NULL) {
        func_02017768(p, 1);
        *(u8 **) p              = data_02132364;
        *(Obj **) (p + 0x90)    = arg0;
        *(s32 *) (p + 0x14)     = (*(s32 *) (p + 0x14) & ~0xF000) | 0x6000;
        *(s32 *) (p + 0x14)     = (*(s32 *) (p + 0x14) & ~0xC00) | 0x400;
        t                       = data_0213e3c0[2];
        *(s32 *) (F + 0x50 - 4) = t;
        *(s32 *) (p + 0x50)     = t;
        t                       = data_0213e3c0[3];
        *(s32 *) (F + 0x54 - 4) = t;
        *(s32 *) (p + 0x54)     = t;
        func_02016708(p, data_0211f810);
        *(s32 *) (F + 0x30 - 4) = -0x8000;
        *(s32 *) (F + 0x34 - 4) = 0x10000;
        *(s32 *) (F + 0x38 - 4) = 0x8000;
        *(s32 *) (F + 0x2C - 4) = -0x10000;
        func_02017380(p, *(W32 *) (F + 0x2C - 4), *(W32 *) (F + 0x30 - 4), *(W32 *) (F + 0x34 - 4), *(W32 *) (F + 0x38 - 4));
    }
    arg0->x4fc = p;
    *(s32 *) (arg0->x4f8 + 4) &= ~1;
    *(s32 *) (arg0->x4fc + 4) &= ~1;

    p = func_02046814(0x94, 0, 4);
    if (p != NULL) {
        func_02017768(p, 0);
        *(u8 **) p           = data_02132390;
        *(Obj **) (p + 0x90) = arg0;
        func_02015354(F + 0x64 - 4, 0x35);
        func_02015354(F + 0x60 - 4, 0x56);
        func_0206fa04(F + 0x58 - 4, F + 0x60 - 4, F + 0x64 - 4);
        func_0206e260(p + 0x50, F + 0x58 - 4);
        func_0206e28c(p, 0);
        func_02015354(F + 0x74 - 4, 0x70);
        func_02015354(F + 0x70 - 4, 0xA0);
        func_02015354(F + 0x6C - 4, 0);
        func_02015354(F + 0x68 - 4, 0);
        func_02017380(p, *(W32 *) (F + 0x68 - 4), *(W32 *) (F + 0x6C - 4), *(W32 *) (F + 0x70 - 4), *(W32 *) (F + 0x74 - 4));
    }
    arg0->x500 = p;

    *(volatile u16 *) 0x04001048 = 0x3F;
    *(volatile u16 *) 0x0400104A = 0x35;
    *(volatile u16 *) 0x04001040 = 0x56F6;
    *(volatile u16 *) 0x04001044 = 0x34A5;
    *(volatile u32 *) 0x04001000 |= 0x2000;
    arg0->x518              = 0;
    arg0->x514              = 0;
    *(s32 *) (F + 0x14 - 4) = 0;
    *(s32 *) (F + 0x3C - 4) = 0;
    arg0->x52c              = 0;
    *(s32 *) (F + 0x18 - 4) = 0;
    *(s32 *) (F + 0x40 - 4) = 0;
    arg0->x530              = 0;
    arg0->x634              = 1;
}
