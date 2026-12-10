/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func01FFD3F8Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    u8 unk_0C[0x14];
    void (*unk_20)(struct Func01FFD3F8Obj *);
    u8 unk_24[0x6D];
    u8 unk_91;
} Func01FFD3F8Obj;

typedef struct Func01FFD3F8Data {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
} Func01FFD3F8Data;

void func_020f0a9c(M2C_UNK, M2C_UNK);

void func_01ffd3f8(s32 arg0, s32 arg1, s32 arg2) {
    Func01FFD3F8Obj *obj  = (Func01FFD3F8Obj *) arg0;
    Func01FFD3F8Data *dat = (Func01FFD3F8Data *) arg2;
    s32 var_r0;
    u8 var_r4;

    if (obj->unk_20 != NULL) {
        var_r4 = obj->unk_91;
    } else {
        var_r4 = 0;
    }
    if (var_r4 == 1) {
        obj->unk_08 = obj->unk_08 & ~0x40;
        obj->unk_20(obj);
        if (obj->unk_20 != NULL) {
            var_r4 = obj->unk_91;
        } else {
            var_r4 = 0;
        }
        var_r0 = obj->unk_08 & 0x40;
    } else {
        var_r0 = 0;
    }
    if ((var_r0 == 0) && !(obj->unk_08 & 0x100)) {
        func_020f0a9c(arg2 + dat->unk_08, dat->unk_0C);
    }
    if (var_r4 == 2) {
        obj->unk_08 = obj->unk_08 & ~0x40;
        obj->unk_20(obj);
        if (obj->unk_20 != NULL) {
            var_r4 = obj->unk_91;
        } else {
            var_r4 = 0;
        }
    }
    if (var_r4 != 3) {
        return;
    }
    obj->unk_08 = obj->unk_08 & ~0x40;
    obj->unk_20(obj);
}
