/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020289E0Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by func_02018aa8 */
    u8 unk_24[4];
    u8 unk_28;
    u8 unk_29;
} Func020289E0Obj;

typedef struct Func020289E0Params {
    u8 unk_00[0x10];
    u8 unk_10;
    u8 unk_11;
} Func020289E0Params;

void func_02018aa8(M2C_UNK, M2C_UNK);

void func_020289e0(s32 arg0, s32 arg1) {
    Func020289E0Obj *obj       = (Func020289E0Obj *) arg0;
    Func020289E0Params *params = (Func020289E0Params *) arg1;

    func_02018aa8((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
    obj->unk_29 = params->unk_11;
}
