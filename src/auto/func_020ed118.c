/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ed118Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u16 unk_0C;
} Func020ed118Obj;

s32 func_020ed4a0();                                /* extern */
u16 func_020ed4b8(void *, u16);                     /* extern */

s32 func_020ed118(Func020ed118Obj *arg0) {
    if (func_020ed4a0() != 0) {
        return 0;
    }
    arg0->unk_0A = func_020ed4b8(arg0, arg0->unk_0A);
    arg0->unk_0C = (u16) (arg0->unk_0C + 1);
    return 1;
}
