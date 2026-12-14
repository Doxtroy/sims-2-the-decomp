/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020db130Obj {
    u8 unk_00[0x64];
    s32 unk_64;
} Func020db130Obj;

s32 func_020db130(Func020db130Obj *arg0, s32 arg1) {
    arg0->unk_64 = arg1;
    return arg0->unk_64;
}
