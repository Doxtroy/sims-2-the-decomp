/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020679C0Obj {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x2C];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x4];
    /* 0x6C */ s32 unk_6C;
} Func020679C0Obj;

M2C_UNK func_0206af80(s32);

void func_020679c0(void *arg0) {
    Func020679C0Obj *obj = arg0;

    if (obj->unk_64 != 0) {
        return;
    }
    if (obj->unk_6C != 1) {
        return;
    }
    func_0206af80(obj->unk_34);
}
