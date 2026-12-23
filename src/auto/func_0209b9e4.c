/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209B9E4Obj {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19[3];
    /* 0x1C */ s32 unk_1C;
} Func0209B9E4Obj;

M2C_UNK func_0209b2fc();                            /* extern */

void *func_0209b9e4(void *arg0) {
    Func0209B9E4Obj *obj = arg0;

    func_0209b2fc();
    obj->unk_1C = 0;
    obj->unk_18 = 0x12;
    return obj;
}
