/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02027244Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by func_02018aa8 */
    u8 unk_24[4];
    s32 unk_28;
    s32 unk_2C;
} Func02027244Obj;

typedef struct Func02027244Params {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
} Func02027244Params;

void func_02018aa8(M2C_UNK, M2C_UNK);

void func_02027244(s32 arg0, s32 arg1) {
    Func02027244Obj *obj       = (Func02027244Obj *) arg0;
    Func02027244Params *params = (Func02027244Params *) arg1;

    func_02018aa8((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
    obj->unk_2C = params->unk_14;
}
