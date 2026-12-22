/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_021278d4;
extern u8 data_021278f4;
extern u8 *data_0213e2f4;

extern s32 func_020521e0(s32);
extern s32 func_020512c0(s32, s32, s32, s32, s32);
extern u8 *func_02046814(s32, s32, s32);
extern u8 *func_020170c4(u8 *, s32);
extern void func_02049a88(u8 *, s32);
extern void func_02016708(u8 *, void *);
extern void func_020168a4(u8 *, s32);
extern s32 func_020cbec4(void);
extern s32 func_020c481c(void);
extern void func_02050a78(u8 *, s32);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213e2f4 + 0x479c);
    if (idx < 0) {
        idx = func_020c481c();
    }
    return g + 0x220 + idx * 0x44;
}

void func_020cdac4(u8 *a) {
    u8 fr[0x20];
    u8 *o;
    s32 h;

    h                    = func_020512c0(1, 0x7f, 0xc, func_020521e0(0x7ea), 1);
    *(s32 *) (fr + 0x4)  = 0x50000;
    *(s32 *) (fr + 0x14) = 0x50000;
    *(s32 *) (fr + 0x0)  = 0xd2000;
    *(s32 *) (fr + 0x10) = 0xd2000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x40) = o;
    func_02049a88(*(u8 **) (a + 0x40), 0);
    func_02016708(*(u8 **) (a + 0x40), &data_021278d4);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x50) = *(s32 *) (fr + 0x10);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x54) = *(s32 *) (fr + 0x14);
    func_020168a4(*(u8 **) (a + 0x40), 2);
    *(s32 *) (fr + 0xc)  = 0x50000;
    *(s32 *) (fr + 0x1c) = 0x50000;
    *(s32 *) (fr + 0x8)  = 0xd2000;
    *(s32 *) (fr + 0x18) = 0xd2000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x48) = o;
    func_02049a88(*(u8 **) (a + 0x48), 3);
    func_02016708(*(u8 **) (a + 0x48), &data_021278f4);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x50) = *(s32 *) (fr + 0x18);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x54) = *(s32 *) (fr + 0x1c);
    func_020168a4(*(u8 **) (a + 0x48), 1);
    o                = *(u8 **) (a + 0x48);
    *(u32 *) (o + 4) = *(u32 *) (o + 4) | 0x10;
    func_02050a78(GetPlayer(func_020cbec4()) + 0x14, 0);
    func_020512c0(h, 0x35, 0x62, func_020521e0(0x80c), 0);
}
