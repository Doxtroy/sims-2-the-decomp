#include "m2c.h"

typedef struct Func02073580Obj {
    u8 unk_00[0x210];
    s32 unk_210[1];
} Func02073580Obj;

void func_02073580(s32 arg0, s32 arg1, s32 arg2) {
    Func02073580Obj *p;
    s32 sh;
    p                     = (Func02073580Obj *) arg0;
    sh                    = arg1 & 0x1F;
    p->unk_210[arg1 >> 5] = (~(1 << sh) & p->unk_210[arg1 >> 5]) | (arg2 << sh);
}
