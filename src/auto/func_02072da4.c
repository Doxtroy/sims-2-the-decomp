#include "m2c.h"

typedef struct Func02072DA4Obj {
    u8 unk_00[0x31C];
    u16 unk_31C[1]; /* indexed by arg1, real length unknown */
} Func02072DA4Obj;

u16 func_02072da4(s32 arg0, s32 arg1) {
    Func02072DA4Obj *obj = (Func02072DA4Obj *) arg0;

    return obj->unk_31C[arg1];
}
