/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02037E78Obj {
    u8 unk_00[4];
    void *unk_04;
} Func02037E78Obj;

void func_02011090(void *, s32, s32, s32, s32);

void func_02037e78(void *arg0) {
    Func02037E78Obj *obj = arg0;

    func_02011090(obj->unk_04, 0x44, 1, 1, 0);
}
