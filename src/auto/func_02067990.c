/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02067990Obj {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x28];
    /* 0x64 */ s32 unk_64;
} Func02067990Obj;

M2C_UNK func_0206c5bc(s32);                         /* extern */

void func_02067990(void *arg0) {
    Func02067990Obj *obj = arg0;

    if (obj->unk_64 != 1) {
        return;
    }
    func_0206c5bc(obj->unk_38);
}
