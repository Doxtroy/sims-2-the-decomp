/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_0200aac4(u8 *, s32);
void func_0200eb18(u8 *);
void func_02011090(u8 *, s32, s32, s32, s32);
void func_020467cc(s32);
s32 func_02046814(s32, s32, s32);
s32 func_0204c9f8(s32);
u8 *func_020871f0(s32, s32, s32);
void func_020b8f68(u8 *);
void func_020b982c(u8 *);
void func_020b995c(u8 *, u16, s32, u16);
void func_020bc0e0(s32, u16);
void func_020bc35c(s32);
s32 func_020bc380(void);
extern u8 data_021181d4[];
extern u8 data_021181d8[];
extern u8 *data_02139e64;
extern u8 *data_0213e2f4;
extern s32 data_0213e440;

void func_02031bb4(u8 *arg0) {
    u8 *o;
    u16 k;
    u32 id;
    s32 t5;
    s32 v;
    u8 *e;

    o = *(u8 **) (arg0 + 4);
    k = *(u16 *) (o + 0x1FE);
    if (k == 0x8E) {
        if (((u32) (*(u16 *) (o + 0x1F8) << 31) >> 31) != 1) {
            return;
        }
        func_020b982c(o + 0x14C);
        id = *(u16 *) (arg0 + 0x78);
        func_020b995c(*(u8 **) (arg0 + 4) + 0x14C, *(u16 *) (data_021181d8 + id * 8), *(s32 *) (data_021181d4 + id * 8),
                      *(u16 *) (data_021181d8 + 2 + id * 8));
        *(u16 *) (*(u8 **) (arg0 + 4) + 0xA) = *(u16 *) (arg0 + 0x78);
        *(u16 *) (data_0213e2f4 + 0x47D0)    = *(u16 *) (arg0 + 0x78);
        func_020b8f68(*(u8 **) (arg0 + 4) + 0x14C);
        func_0200eb18(*(u8 **) (arg0 + 4));
        func_02011090(*(u8 **) (arg0 + 4), 0x8F, 0, 1, 0);
        t5 = *(s32 *) (arg0 + 0x2C);
        if (t5 != 0) {
            func_020bc35c(t5);
            func_020467cc(t5);
        }
        *(s32 *) (arg0 + 0x2C) = 0;
        return;
    }
    if (k == 0x8F) {
        s32 r2;
        s32 r1;
        if (((u32) (*(u16 *) (o + 0x1F8) << 31) >> 31) != 1) {
            return;
        }
        k  = *(u16 *) (arg0 + 0x78);
        r2 = 0x14B;
        if (k == 0x3A) {
            r2 = 5;
        } else if (k == 0x39) {
            r2 = 0x128;
        }
        if (r2 != 0x14B) {
            e                = func_020871f0(data_0213e440, 0xB, r2);
            *(s32 *) (e + 4) = *(s32 *) (e + 4) | 0x10000000;
        }
        o                    = *(u8 **) (arg0 + 4);
        r1                   = 1;
        *(u16 *) (o + 0x1F8) = *(u16 *) (o + 0x1F8) | 0x40;
        arg0[0x33]           = arg0[0x33] - 1;
        if (arg0[0x33] == 0) {
            arg0[0x33] = func_0204c9f8(6) + 6;
            r1         = 2;
        }
        func_02011090(*(u8 **) (arg0 + 4), func_0200aac4(*(u8 **) (arg0 + 4), r1), 1, 1, 0);
        *(u16 *) (arg0 + 0x78) = 0;
        *(s32 *) data_0213e2f4 = *(s32 *) data_0213e2f4 & ~0x80;
        e                      = *(u8 **) (data_02139e64 + 0xDAC);
        if (e != NULL) {
            v = *(s32 *) (e + 4);
        } else {
            v = 0x32;
        }
        if (v == 0xC) {
            *(s32 *) (e + 0x6C) = 0;
        }
        return;
    }
    *(u16 *) (o + 0x1F8) = *(u16 *) (o + 0x1F8) & ~0x40;
    func_02011090(*(u8 **) (arg0 + 4), 0x8E, 0, 1, 0);
    v = func_02046814(0x10, 3, 4);
    if (v != 0) {
        v = func_020bc380();
    }
    *(s32 *) (arg0 + 0x2C) = v;
    func_020bc0e0(*(s32 *) (arg0 + 0x2C), *(u16 *) (data_021181d8 + *(u16 *) (arg0 + 0x78) * 8));
}
