/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ed0b4Obj {
    u8 unk_00[0x8];
    u16 unk_08;
    u8 unk_0A[0x2];
    u16 unk_0C;
} Func020ed0b4Obj;

s32 func_020ed48c();                                /* extern */
u16 func_020ed4b8(void *, u16);                     /* extern */

s32 func_020ed0b4(Func020ed0b4Obj *arg0) {
    if (func_020ed48c() != 0) {
        return 0;
    }
    arg0->unk_08 = func_020ed4b8(arg0, arg0->unk_08);
    arg0->unk_0C = (u16) (arg0->unk_0C - 1);
    return 1;
}
