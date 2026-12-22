/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020179BCObj {
    u8 unk_00[0x14];
    s32 unk_14;
    u8 unk_18[0x78];
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
} Func020179BCObj;

M2C_UNK func_020165bc(void *, u8);                  /* extern */
M2C_UNK func_02016708(void *, s32);                 /* extern */

void func_020179bc(void *arg0, s32 arg1) {
    Func020179BCObj *obj = arg0;

    obj->unk_14 = (obj->unk_14 & ~0xF000) | (((obj->unk_94 + arg1) & 0xF) << 0xC);
    func_02016708(obj, obj->unk_90 + (arg1 * 8));
    func_020165bc(obj, (u8) obj->unk_98);
}
