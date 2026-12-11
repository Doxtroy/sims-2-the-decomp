/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02127a10;
extern u8 data_02127a30;
extern u8 *data_0213e434;

extern s32 func_02052258(s32);
extern s32 func_02051338(s32, s32, s32, s32, s32);
extern u8 *func_0204688c(s32, s32, s32);
extern u8 *func_020170c4(u8 *, s32);
extern void func_02049b00(u8 *, s32);
extern void func_02016708(u8 *, void *);
extern void func_020168a4(u8 *, s32);
extern s32 func_020cc000(void);
extern s32 func_020c48e4(void);
extern void func_02050af0(u8 *, s32);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213e434 + 0x479c);
    if (idx < 0) {
        idx = func_020c48e4();
    }
    return g + 0x220 + idx * 0x44;
}

void func_020cda54(u8 *a) {
    u8 fr[0x24];
    u8 *o;
    s32 h;

    h                    = func_02051338(1, 0x7f, 0xc, func_02052258(0x7ea), 1);
    *(s32 *) (fr + 0x4)  = 0x50000;
    *(s32 *) (fr + 0x14) = 0x50000;
    *(s32 *) (fr + 0x0)  = 0xd2000;
    *(s32 *) (fr + 0x10) = 0xd2000;
    o                    = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x40) = o;
    func_02049b00(*(u8 **) (a + 0x40), 0);
    func_02016708(*(u8 **) (a + 0x40), &data_02127a10);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x50) = *(s32 *) (fr + 0x10);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x54) = *(s32 *) (fr + 0x14);
    func_020168a4(*(u8 **) (a + 0x40), 2);
    *(s32 *) (fr + 0xc)  = 0x50000;
    *(s32 *) (fr + 0x1c) = 0x50000;
    *(s32 *) (fr + 0x8)  = 0xd2000;
    *(s32 *) (fr + 0x18) = 0xd2000;
    o                    = func_0204688c(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x48) = o;
    func_02049b00(*(u8 **) (a + 0x48), 3);
    func_02016708(*(u8 **) (a + 0x48), &data_02127a30);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x50) = *(s32 *) (fr + 0x18);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x54) = *(s32 *) (fr + 0x1c);
    func_020168a4(*(u8 **) (a + 0x48), 1);
    func_02050af0(GetPlayer(func_020cc000()) + 0x14, 0);
    func_02051338(h, 0x35, 0x62, func_02052258(0x80c), 0);
    o                = *(u8 **) (a + 0x48);
    *(u32 *) (o + 4) = *(u32 *) (o + 4) | 0x10;
}
