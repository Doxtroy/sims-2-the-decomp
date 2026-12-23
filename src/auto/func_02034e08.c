/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02034E08Params {
    u8 unk_00[0xC]; /* copied by func_02018aa8 */
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14[4];
    u8 unk_18;
} Func02034E08Params;

typedef struct Func02034E08Obj {
    u8 unk_00[0x18];
    Func02034E08Params unk_18;
} Func02034E08Obj;

void func_02018aa8(M2C_UNK, M2C_UNK);

void func_02034e08(s32 arg0, s32 arg1) {
    Func02034E08Obj *obj       = (Func02034E08Obj *) arg0;
    Func02034E08Params *params = (Func02034E08Params *) arg1;

    func_02018aa8((s32) &obj->unk_18, (s32) params);
    obj->unk_18.unk_10 = params->unk_10;
    obj->unk_18.unk_18 = params->unk_18;
}
