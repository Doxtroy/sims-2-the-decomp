#include "globals.h"
#include "m2c.h"

typedef struct Func020570e4Obj {
    u8 unk_00[0x14];
    s32 unk_14;
} Func020570e4Obj;

M2C_UNK func_02016708(void *, M2C_UNK *);           /* extern */

void func_020570e4(void *arg0) {
    Func020570e4Obj *obj = arg0;

    obj->unk_14 = (obj->unk_14 & ~0xF000) | 0x4000;
    func_02016708(obj, &data_0211e83c);
}
