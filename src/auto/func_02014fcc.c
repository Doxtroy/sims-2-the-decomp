/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_01ffb024(void *, void *);              /* extern */
M2C_UNK func_01ffb0d8(void *, void *);              /* extern */
s32 func_02044690(void *, u16);                     /* extern */

typedef struct Func02014fccEntry {
    u8 unk_00[4];
    u16 unk_04;
} Func02014fccEntry;

typedef struct Func02014fccObj {
    u8 unk_00[0x68];
    u8 unk_68[4];
    Func02014fccEntry *unk_6C;
    u8 unk_70;
    u8 unk_71[5];
    u16 unk_76;
} Func02014fccObj;

void func_02014fcc(void *arg0, s32 arg1) {
    Func02014fccObj *obj = arg0;
    u16 temp_r4;

    if (obj->unk_70 == 0) {
        return;
    }
    temp_r4 = obj->unk_6C[arg1].unk_04;
    if (temp_r4 == obj->unk_76) {
        return;
    }
    func_01ffb024(obj->unk_68, obj);
    if (func_02044690(obj->unk_68, temp_r4) == 0) {
        return;
    }
    func_01ffb0d8(obj->unk_68, obj);
}
