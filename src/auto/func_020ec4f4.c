#include "m2c.h"

typedef struct Func020EC4F4Obj {
    s32 unk_00;
    u8 unk_04[6];
    u16 unk_0A;
} Func020EC4F4Obj;

typedef struct Func020EC4F4Entry {
    u8 unk_00[4];
    s32 unk_04;
} Func020EC4F4Entry;

s32 func_020ec4f4(Func020EC4F4Obj *arg0, s32 arg1) {
    if (arg1 == 0) {
        return arg0->unk_00;
    }
    return ((Func020EC4F4Entry *) (arg1 + arg0->unk_0A))->unk_04;
}
