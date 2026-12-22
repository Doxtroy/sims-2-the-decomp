/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_01ffabc8(void *, M2C_UNK, M2C_UNK);
s32 func_01ffaf28(void *, M2C_UNK, void *);
M2C_UNK func_02011080(void *, s32, M2C_UNK);
M2C_UNK func_02011090(void *, u16, M2C_UNK, M2C_UNK, s32);
M2C_UNK func_02018af0(void *, M2C_UNK, s8 *, M2C_UNK);
M2C_UNK func_02052a10(s32, u8);
void *func_02084764(s32);
M2C_UNK func_020b8aa4(void *);
M2C_UNK func_020b8c0c(void *);
M2C_UNK func_020d516c(s32, void *);
extern u8 data_0213df5c;
extern u8 data_0213e0a8;

void func_0201cce8(u8 *o) {
    u8 fr[16];
    s32 v;
    s32 old;
    u8 flag;
    enum {
        Z0 = 0
    } z;
    s32 t3;

    v                   = *(s32 *) (o + 0x30);
    *(s32 *) (o + 0x30) = v - 1;
    if (v > 0) {
        return;
    }
    if (o[0x52] != 0) {
        *(u32 *) (*(u8 **) (o + 0x38) + 4) = *(u32 *) (*(u8 **) (o + 0x38) + 4) | 1;
    }
    if (*(s32 *) (o + 0x34) != 0) {
        func_02011080(*(u8 **) (o + 0x38), *(s32 *) (o + 0x34), 0);
    }
    switch (o[0x14]) {
        case 0:
            if (o[0x1A] != 0) {
                if (o[0x50] != 0) {
                    func_020b8c0c(*(u8 **) (o + 0x38) + 0x14C);
                }
                if (*(u16 *) (o + 0x48) != 0x135) {
                    func_02011090(*(u8 **) (o + 0x38), *(u16 *) (o + 0x48), (o[0x4B] != 0), (o[0x4C] != 0), (o[0x4F] != 0));
                    if (o[0x51] != 0) {
                        func_020b8aa4(*(u8 **) (o + 0x38) + 0x14C);
                    }
                }
                if (*(u16 *) (o + 0x48) == 0x135 || o[0x4B] != 0 || o[0x4E] != 0) {
                    o[0x13] = 1;
                }
                if (*(s32 *) (o + 0x28) != -1) {
                    old                 = *(s32 *) (o + 0x2C);
                    *(s32 *) (o + 0x2C) = old - 1;
                    if (old == 0) {
                        func_020d516c(*(s32 *) (o + 0x28), *(u8 **) (o + 0x38) + 0x78);
                    }
                }
            }
            o[0x14] = 1;
            break;
        case 1:
            if (o[0x4B] == 0) {
                if (*(s32 *) (o + 0x28) != -1) {
                    old                 = *(s32 *) (o + 0x2C);
                    *(s32 *) (o + 0x2C) = old - 1;
                    if (old == 0) {
                        func_020d516c(*(s32 *) (o + 0x28), *(u8 **) (o + 0x38) + 0x78);
                    }
                }
                if (((u32) (*(u16 *) (*(u8 **) (o + 0x38) + 0x100 + 0xF8) << 31) >> 31) == 1) {
                    if (o[0x4D] == 1) {
                        fr[0] = 0;
                        func_02018af0(*(u8 **) (o + 0x38) + 0x128, 4, (s8 *) fr, 2);
                    }
                    if (func_01ffaf28(*(u8 **) (o + 0x38) + 0xE0, 4, o) != 0) {
                        func_01ffabc8(*(u8 **) (o + 0x38) + 0xE0, 4, 1);
                    }
                    flag = o[0x4A];
                    if (flag != 0) {
                        func_02052a10(
                            (s32) (*(u8 **) ((u8 *) func_02084764(*(s32 *) (*(u8 **) &data_0213e0a8 + 0xFC)) + 4) + 0x24),
                            flag);
                    }
                    o[0x13] = 1;
                }
            }
            break;
        default:
            break;
    }
    if (*(u8 **) (o + 0x38) != *(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8)) {
        return;
    }
    z                          = 0;
    *(volatile s32 *) (fr + 4) = z; // volatile: dead stack store kept by the target
    *(volatile s32 *) (fr + 8) = z; // volatile: dead stack store kept by the target
    if (*(s32 *) (o + 0x44) != z) {
        t3                          = *(volatile s32 *) (o + 0x44); // volatile: target reloads o+0x44 after the compare
        *(volatile s32 *) (fr + 12) = t3; // volatile: stack store kept by the target
        *(s32 *) (*(u8 **) &data_0213df5c + 0x2000 + 0x178) = t3;
    }
    t3 = *(s32 *) (o + 0x3C);
    if (t3 == -1) {
        return;
    }
    {
        u8 *d1               = *(u8 **) &data_0213df5c;
        s32 k                = 0x216c;
        s32 t2               = *(s32 *) (o + 0x40);
        u8 *gq               = d1 + k;
        *(s32 *) (gq + 0x6C) = t3;
        *(s32 *) (gq + 0x70) = t2;
    }
}
