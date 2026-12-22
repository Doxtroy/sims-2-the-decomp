/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_0201c9f0(void *);                      /* extern */
M2C_UNK func_0201d10c(void *);                      /* extern */
M2C_UNK func_02019ccc(void *);                      /* extern */
M2C_UNK func_01ffabc8(void *, s32, s32);            /* extern */
M2C_UNK func_01ffac40(void *, void *);              /* extern */
M2C_UNK func_02027708(void *);                      /* extern */
M2C_UNK func_020117e8();                            /* extern */
M2C_UNK func_02018ac4(void *);                      /* extern */
s32 func_0202201c(void *, s32);                     /* extern */
s32 func_020235e8(void *);
void func_02022f54(u8 *arg0, s32 arg1);

void func_02022d88(u8 *arg0, s32 arg1) {
    u8 fr[0xC4];
    s32 t;

    if (func_020235e8(arg0) == 4) {
        func_02022f54(arg0, arg1);
        return;
    }
    func_0201c9f0(fr + 0x08);
    func_0201d10c(fr + 0x3C);
    func_02019ccc(fr + 0x78);
    *(s32 *) (arg0 + 0x44) = arg1;
    func_01ffabc8((void *) (arg1 + 0xE0), 5, 1);
    func_01ffac40(*(u8 **) (arg0 + 4) + 0xE0, arg0);
    func_02027708(fr + 0xA8);
    *(s32 *) (fr + 0xC0) = arg1;
    *(s32 *) (fr + 0xB8) = *(s32 *) (arg0 + 4);
    *(s16 *) (fr + 0xBC) = 0x23;
    func_020117e8(*(s32 *) (arg0 + 4), 0x21, fr + 0xA8, arg0);
    if (func_020235e8(arg0) != 3) {
        *(s16 *) (fr + 0x6C) = 0x76;
        t                    = func_0202201c(arg0, 0);
        *(s32 *) (fr + 0x4C) = t;
        func_020117e8(*(s32 *) (arg0 + 4), 3, fr + 0x3C, arg0);
    }
    *(s16 *) (fr + 0x6C) = 0x75;
    t                    = func_0202201c(arg0, 1);
    *(s32 *) (fr + 0x4C) = t;
    func_020117e8(*(s32 *) (arg0 + 4), 3, fr + 0x3C, arg0);
    *(s16 *) (fr + 0xBC) = 0x24;
    func_020117e8(*(s32 *) (arg0 + 4), 0x21, fr + 0xA8, arg0);
    *(s32 *) (fr + 0xA0) = arg1;
    *(s16 *) (fr + 0x94) = 0x135;
    func_020117e8(*(s32 *) (arg0 + 4), 0x10, fr + 0x78, arg0);
    *(s16 *) (fr + 0x34) = 3;
    *(s32 *) (fr + 0x24) = arg1;
    *(s32 *) (fr + 0x00) = 0xC000;
    *(s32 *) (fr + 0x04) = 0xC000;
    *(s32 *) (fr + 0x2C) = 0xC000;
    func_020117e8(*(s32 *) (arg0 + 4), 0x1B, fr + 0x08, arg0);
    *(s32 *) (fr + 0x4C) = -1;
    *(s16 *) (fr + 0x6C) = 0;
    *(u8 *) (fr + 0x6F)  = 1;
    func_020117e8(arg1, 3, fr + 0x3C, 0);
    func_02018ac4(fr + 0xA8);
    func_02018ac4(fr + 0x78);
    func_02018ac4(fr + 0x3C);
    func_02018ac4(fr + 0x08);
}
