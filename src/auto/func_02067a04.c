/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02067A04Obj {
    u8 unk_00[0x34];
    s32 unk_34;
    u8 unk_38[0x2C];
    s32 unk_64;
} Func02067A04Obj;

void func_0206b04c(s32, s32);

void func_02067a04(void *arg0, s32 arg1) {
    Func02067A04Obj *obj = arg0;

    if (obj->unk_64 != 0) {
        return;
    }
    func_0206b04c(obj->unk_34, arg1);
}
