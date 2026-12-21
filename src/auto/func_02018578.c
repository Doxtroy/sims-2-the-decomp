/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void *func_020170c4(void *, M2C_UNK);               /* extern */
M2C_UNK func_020181e4(void *, M2C_UNK);             /* extern */
void *func_0204688c(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */

typedef struct Func02018578Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[8];
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[0x2E];
    u16 unk_46;
    s8 unk_48;
} Func02018578Obj;

void *func_02018578(M2C_UNK arg0) {
    void *mem;
    Func02018578Obj *obj;

    mem = func_0204688c(0x74, 0, 4);
    obj = mem;
    if (obj != NULL) {
        obj = func_020170c4(mem, 0);
    }
    obj->unk_04 = obj->unk_04 | 0x200009;
    obj->unk_48 = 1;
    obj->unk_10 = obj->unk_10 & ~0x2000;
    obj->unk_14 = obj->unk_14 & ~0xC00;
    obj->unk_14 = obj->unk_14 & ~0xF000;
    obj->unk_14 = (obj->unk_14 & ~0x3FF) | (obj->unk_46 & 0x3FF);
    obj->unk_10 = (obj->unk_10 & ~0xC000) | 0x4000;
    func_020181e4(obj, arg0);
    return obj;
}
