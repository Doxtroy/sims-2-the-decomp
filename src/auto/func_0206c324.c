/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206C324Obj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x88];
    /* 0x90 */ s32 unk_90;
} Func0206C324Obj;

M2C_UNK func_0206d07c(s32);                         /* extern */

void func_0206c324(void *arg0) {
    Func0206C324Obj *obj = arg0;

    if ((obj->unk_04 & 1) != 1) {
        return;
    }
    func_0206d07c(obj->unk_90);
}
