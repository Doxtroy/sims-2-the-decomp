/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020168a4Obj {
    u8 unk_00[0x14];
    s32 unk_14;
} Func020168a4Obj;

void func_020168a4(Func020168a4Obj *arg0, s32 arg1) {
    arg0->unk_14 = (arg0->unk_14 & ~0xC00) | ((arg1 & 3) << 0xA);
}
