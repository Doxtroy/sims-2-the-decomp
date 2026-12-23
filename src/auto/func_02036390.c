/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02036390Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by func_02018aa8 */
    u8 unk_24[4];
    s32 unk_28;
} Func02036390Obj;

typedef struct Func02036390Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02036390Params;

void func_02018aa8(M2C_UNK, M2C_UNK);

void func_02036390(s32 arg0, s32 arg1) {
    Func02036390Obj *obj       = (Func02036390Obj *) arg0;
    Func02036390Params *params = (Func02036390Params *) arg1;

    func_02018aa8((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
}
