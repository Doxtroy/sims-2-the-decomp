/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02089DC0Obj {
    u8 unk_00[0x76];
    u8 unk_76[0x36];
    u8 unk_AC[0x10];
    s8 unk_BC;
    u8 unk_BD[2];
    s8 unk_BF;
    u8 unk_C0[4];
    s8 unk_C4;
} Func02089DC0Obj;

M2C_UNK func_02046384(void *, M2C_UNK, M2C_UNK);    /* extern */

void *func_02089dc0(void *arg0) {
    Func02089DC0Obj *obj = arg0;

    obj->unk_BC = 0;
    obj->unk_BF = -1;
    obj->unk_C4 = 0;
    func_02046384(obj->unk_76, 0, sizeof(obj->unk_76));
    return obj;
}
